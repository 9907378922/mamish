/*
 * gpio_ctrl.c  --  8 x GPIO / PWM output controller
 *
 *  Pins, names aur PWM enable flags  ->  config.h  se aate hain.
 */
#include "gpio_ctrl.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include <string.h>

static const char *TAG = LOG_TAG_GPIO;

/* Runtime state (duty for PWM pins, level for plain GPIO) */
static int  s_duty[NUM_OUTPUTS];
static bool s_state[NUM_OUTPUTS];

#define LEDC_MODE        LEDC_LOW_SPEED_MODE
#define LEDC_TIMER       LEDC_TIMER_0
#define LEDC_DUTY_RES    PWM_RESOLUTION_BITS
#define LEDC_FREQ        PWM_FREQ_HZ
#define LEDC_DUTY_MAX    ((1 << PWM_RESOLUTION_BITS) - 1)

static ledc_channel_t chan_of(int idx) { return (ledc_channel_t)idx; }

void gpio_ctrl_init(void)
{
    /* --- Plain GPIO configuration --- */
    uint64_t mask = 0;
    for (int i = 0; i < NUM_OUTPUTS; ++i) {
        mask |= (1ULL << OUTPUT_PINS[i].pin);
    }
    gpio_config_t io = {
        .pin_bit_mask = mask,
        .mode         = GPIO_MODE_OUTPUT,
        .pull_up_en   = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type    = GPIO_INTR_DISABLE,
    };
    gpio_config(&io);

    /* --- LEDC timer for all PWM channels --- */
    ledc_timer_config_t timer = {
        .speed_mode      = LEDC_MODE,
        .timer_num       = LEDC_TIMER,
        .duty_resolution = LEDC_DUTY_RES,
        .freq_hz         = LEDC_FREQ,
        .clk_cfg         = LEDC_AUTO_CLK,
    };
    ledc_timer_config(&timer);

    /* --- Per-pin LEDC channel setup (only if pwm_enable) --- */
    for (int i = 0; i < NUM_OUTPUTS; ++i) {
        s_duty[i]  = 0;
        s_state[i] = false;

        if (OUTPUT_PINS[i].pwm_enable) {
            ledc_channel_config_t ch = {
                .gpio_num   = OUTPUT_PINS[i].pin,
                .speed_mode = LEDC_MODE,
                .channel    = chan_of(i),
                .timer_sel  = LEDC_TIMER,
                .intr_type  = LEDC_INTR_DISABLE,
                .duty       = 0,
                .hpoint     = 0,
            };
            ledc_channel_config(&ch);
        } else {
            gpio_set_level(OUTPUT_PINS[i].pin, 0);
        }
        ESP_LOGI(TAG, "Init pin=%d  name=%-10s  pwm=%d",
                 OUTPUT_PINS[i].pin, OUTPUT_PINS[i].name,
                 OUTPUT_PINS[i].pwm_enable);
    }
}

static void write_output(int i, int on, int duty)
{
    if (OUTPUT_PINS[i].pwm_enable) {
        int d = on ? (duty > 0 ? duty : PWM_DEFAULT_DUTY) : 0;
        if (d > LEDC_DUTY_MAX) d = LEDC_DUTY_MAX;
        if (d < 0)             d = 0;
        s_duty[i]  = d;
        s_state[i] = (d > 0);
        ledc_set_duty(LEDC_MODE, chan_of(i), d);
        ledc_update_duty(LEDC_MODE, chan_of(i));
    } else {
        s_state[i] = on ? true : false;
        s_duty[i]  = on ? LEDC_DUTY_MAX : 0;
        gpio_set_level(OUTPUT_PINS[i].pin, on ? 1 : 0);
    }
}

void gpio_ctrl_apply(int i, action_t action)
{
    if (i < 0 || i >= NUM_OUTPUTS) return;

    switch (action) {
    case ACT_ON:
        write_output(i, 1, PWM_DEFAULT_DUTY);
        ESP_LOGI(TAG, "%s -> ON",  OUTPUT_PINS[i].name);
        break;
    case ACT_OFF:
        write_output(i, 0, 0);
        ESP_LOGI(TAG, "%s -> OFF", OUTPUT_PINS[i].name);
        break;
    case ACT_TOGGLE:
        write_output(i, s_state[i] ? 0 : 1, PWM_DEFAULT_DUTY);
        ESP_LOGI(TAG, "%s -> TOGGLE -> %s", OUTPUT_PINS[i].name,
                 s_state[i] ? "ON" : "OFF");
        break;
    case ACT_PWM_UP:
        if (OUTPUT_PINS[i].pwm_enable) {
            int d = s_duty[i] + PWM_STEP;
            if (d > LEDC_DUTY_MAX) d = LEDC_DUTY_MAX;
            write_output(i, 1, d);
            ESP_LOGI(TAG, "%s -> PWM UP -> duty=%d", OUTPUT_PINS[i].name, d);
        }
        break;
    case ACT_PWM_DOWN:
        if (OUTPUT_PINS[i].pwm_enable) {
            int d = s_duty[i] - PWM_STEP;
            if (d < 0) d = 0;
            write_output(i, d > 0 ? 1 : 0, d);
            ESP_LOGI(TAG, "%s -> PWM DOWN -> duty=%d", OUTPUT_PINS[i].name, d);
        }
        break;
    default:
        break;
    }
}

void gpio_ctrl_all(int on)
{
    for (int i = 0; i < NUM_OUTPUTS; ++i) {
        write_output(i, on, on ? PWM_DEFAULT_DUTY : 0);
    }
    ESP_LOGI(TAG, "ALL -> %s", on ? "ON" : "OFF");
}

void gpio_ctrl_handle_command_id(int cmd_id)
{
    for (int k = 0; k < NUM_COMMANDS; ++k) {
        if (VOICE_COMMANDS[k].id == cmd_id) {
            const voice_cmd_t *c = &VOICE_COMMANDS[k];
            ESP_LOGI(TAG, "MATCH: id=%d  phrase='%s'", c->id, c->phrase);
            switch (c->action) {
            case ACT_ALL_ON:  gpio_ctrl_all(1); break;
            case ACT_ALL_OFF: gpio_ctrl_all(0); break;
            default:          gpio_ctrl_apply(c->pin_index, c->action); break;
            }
            return;
        }
    }
    ESP_LOGW(TAG, "No mapping for command id=%d", cmd_id);
}
