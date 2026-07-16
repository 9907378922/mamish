/*
 * app_main.c
 * ------------------------------------------------------------------
 *  ESP32-S3 (N8R2) offline voice control -> 8 GPIO + PWM
 *
 *  Pipeline:
 *      INMP441 (I2S)  ->  AFE (audio front-end)
 *                     ->  WakeNet9 "Hi ESP"
 *                     ->  MultiNet7 (English commands)
 *                     ->  gpio_ctrl_handle_command_id()
 *
 *  Config: main/config.h  (pins, commands, wake word)
 * ------------------------------------------------------------------
 */
#include <stdio.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"
#include "esp_err.h"

#include "esp_afe_sr_models.h"
#include "esp_mn_models.h"
#include "esp_mn_iface.h"
#include "esp_mn_speech_commands.h"
#include "esp_process_sdkconfig.h"
#include "model_path.h"

#include "driver/i2s_std.h"

#include "config.h"
#include "gpio_ctrl.h"

static const char *TAG = LOG_TAG_APP;

/* --- I2S RX (INMP441) ---------------------------------------------------- */
static i2s_chan_handle_t s_i2s_rx = NULL;

static void i2s_mic_init(void)
{
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
    ESP_ERROR_CHECK(i2s_new_channel(&chan_cfg, NULL, &s_i2s_rx));

    i2s_std_config_t std_cfg = {
        .clk_cfg  = I2S_STD_CLK_DEFAULT_CONFIG(16000),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT,
                                                       I2S_SLOT_MODE_MONO),
        .gpio_cfg = {
            .mclk = I2S_GPIO_UNUSED,
            .bclk = I2S_MIC_SCK_PIN,
            .ws   = I2S_MIC_WS_PIN,
            .dout = I2S_GPIO_UNUSED,
            .din  = I2S_MIC_SD_PIN,
            .invert_flags = { 0 },
        },
    };
    std_cfg.slot_cfg.slot_mask = I2S_STD_SLOT_LEFT; /* INMP441 L/R -> GND */
    ESP_ERROR_CHECK(i2s_channel_init_std_mode(s_i2s_rx, &std_cfg));
    ESP_ERROR_CHECK(i2s_channel_enable(s_i2s_rx));
    ESP_LOGI(TAG, "I2S mic ready (SCK=%d WS=%d SD=%d)",
             I2S_MIC_SCK_PIN, I2S_MIC_WS_PIN, I2S_MIC_SD_PIN);
}

static int i2s_read_samples(int16_t *dst, int samples)
{
    /* Read 32-bit mono, downshift to 16-bit */
    static int32_t buf[1024];
    if (samples > 1024) samples = 1024;

    size_t br = 0;
    if (i2s_channel_read(s_i2s_rx, buf, samples * sizeof(int32_t), &br,
                         portMAX_DELAY) != ESP_OK) {
        return 0;
    }
    int n = br / sizeof(int32_t);
    for (int i = 0; i < n; ++i) {
        dst[i] = (int16_t)(buf[i] >> 14);   /* INMP441: 24-bit MSB-aligned */
    }
    return n;
}

/* --- Load MultiNet commands from config.h -------------------------------- */
static void load_commands_from_config(void)
{
    esp_mn_commands_clear();
    for (int k = 0; k < NUM_COMMANDS; ++k) {
        esp_err_t e = esp_mn_commands_add(VOICE_COMMANDS[k].id,
                                          (char *)VOICE_COMMANDS[k].phrase);
        if (e != ESP_OK) {
            ESP_LOGW(TAG, "add fail id=%d '%s'  (%s)",
                     VOICE_COMMANDS[k].id, VOICE_COMMANDS[k].phrase,
                     esp_err_to_name(e));
        }
    }
    esp_mn_error_t *err = esp_mn_commands_update();
    if (err && err->num) {
        for (int i = 0; i < err->num; ++i) {
            ESP_LOGW(TAG, "cmd update err: '%s'", err->phrases[i]->string);
        }
    } else {
        ESP_LOGI(TAG, "Loaded %d commands into MultiNet", NUM_COMMANDS);
    }
}

/* --- Voice task ---------------------------------------------------------- */
static void voice_task(void *arg)
{
    srmodel_list_t *models = esp_srmodel_init("model");
    if (!models) {
        ESP_LOGE(TAG, "esp_srmodel_init failed. Did you flash the 'model' partition?");
        vTaskDelete(NULL);
        return;
    }
    ESP_LOGI(TAG, "Loaded %d model(s) from flash", models->num);
    for (int i = 0; i < models->num; ++i) {
        ESP_LOGI(TAG, "  model[%d] = %s", i, models->model_name[i]);
    }

    /* -- AFE (audio front-end) -- */
    afe_config_t afe_cfg = AFE_CONFIG_DEFAULT();
    afe_cfg.wakenet_model_name = esp_srmodel_filter(models, ESP_WN_PREFIX, NULL);
    afe_cfg.aec_init  = false;
    afe_cfg.se_init   = true;
    afe_cfg.vad_init  = true;
    afe_cfg.pcm_config.total_ch_num = 1;
    afe_cfg.pcm_config.mic_num      = 1;
    afe_cfg.pcm_config.ref_num      = 0;
    afe_cfg.pcm_config.sample_rate  = 16000;
    afe_cfg.afe_perferred_core      = 1;

    esp_afe_sr_iface_t *afe = &ESP_AFE_SR_HANDLE;
    esp_afe_sr_data_t  *afe_data = afe->create_from_config(&afe_cfg);

    int audio_chunk = afe->get_feed_chunksize(afe_data);
    int16_t *feed_buf = malloc(audio_chunk * sizeof(int16_t) *
                               afe_cfg.pcm_config.total_ch_num);
    assert(feed_buf);

    /* -- MultiNet -- */
    char *mn_name = esp_srmodel_filter(models, ESP_MN_PREFIX, ESP_MN_ENGLISH);
    if (!mn_name) {
        ESP_LOGE(TAG, "No English MultiNet model found in flash!");
        vTaskDelete(NULL);
        return;
    }
    esp_mn_iface_t *multinet   = esp_mn_handle_from_name(mn_name);
    model_iface_data_t *mn_data = multinet->create(mn_name, 6000);

    esp_mn_commands_alloc(multinet, mn_data);
    load_commands_from_config();
    multinet->print_active_speech_commands(mn_data);

    ESP_LOGI(TAG, ">>>>>>  Say wake word: 'Hi ESP'  <<<<<<");

    enum { WAITING_WAKE, WAITING_CMD } state = WAITING_WAKE;

    while (1) {
        int n = i2s_read_samples(feed_buf, audio_chunk);
        if (n <= 0) continue;
        afe->feed(afe_data, feed_buf);

        afe_fetch_result_t *res = afe->fetch(afe_data);
        if (!res || res->ret_value != ESP_OK) continue;

        if (state == WAITING_WAKE) {
            if (res->wakeup_state == WAKENET_DETECTED) {
                ESP_LOGI(TAG, "* Wake word detected. Listening for command...");
                multinet->clean(mn_data);
                state = WAITING_CMD;
            }
        } else {
            esp_mn_state_t mn_state = multinet->detect(mn_data, res->data);
            if (mn_state == ESP_MN_STATE_DETECTED) {
                esp_mn_results_t *r = multinet->get_results(mn_data);
                if (r && r->num > 0) {
                    ESP_LOGI(TAG, "* Recognized id=%d '%s' prob=%.2f",
                             r->command_id[0], r->string, r->prob[0]);
                    gpio_ctrl_handle_command_id(r->command_id[0]);
                }
                state = WAITING_WAKE;
                ESP_LOGI(TAG, ">>>>>>  Say wake word: 'Hi ESP'  <<<<<<");
            } else if (mn_state == ESP_MN_STATE_TIMEOUT) {
                ESP_LOGW(TAG, "MultiNet timeout, back to wake state.");
                state = WAITING_WAKE;
                ESP_LOGI(TAG, ">>>>>>  Say wake word: 'Hi ESP'  <<<<<<");
            }
        }
    }
}

/* --- app_main ----------------------------------------------------------- */
void app_main(void)
{
    ESP_LOGI(TAG, "=== ESP32-S3 Offline Voice -> 8 GPIO ===");
    ESP_LOGI(TAG, "Build: " __DATE__ " " __TIME__);

    gpio_ctrl_init();
    i2s_mic_init();

    xTaskCreatePinnedToCore(voice_task, "voice", 8 * 1024, NULL, 5, NULL, 1);
}
