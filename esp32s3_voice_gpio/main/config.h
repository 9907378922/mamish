/*
 * =====================================================================
 *  USER CONFIG FILE  --  Baad me pins / commands / wake word CHANGE
 *  karne ke liye SIRF is file ko edit karo, phir project ko re-build karo.
 * =====================================================================
 *  Board: ESP32-S3-WROOM-1 N8R2 (8 MB Flash, 2 MB PSRAM)
 *  Mic  : INMP441 (I2S)
 * =====================================================================
 */
#pragma once

/* ---------------------------------------------------------------------
 *  1) WAKE WORD
 * ---------------------------------------------------------------------
 *  Available built-in models (choose ONE via menuconfig):
 *     - wn9_hiesp        "Hi ESP"          <-- default (aap ka choice)
 *     - wn9_alexa        "Alexa"
 *     - wn9_jarvis       "Jarvis"
 *     - wn9_hilexin      "Hi Lexin"
 *
 *  Wake word BADALNE ke liye:
 *     idf.py menuconfig  ->  ESP Speech Recognition  ->
 *     Select wake words  ->  (choose model)
 *  Custom wake word ("Dr Dell" jaisa) chahiye to Espressif ki
 *  official service se model file generate karake replace karna hoga.
 * --------------------------------------------------------------------- */


/* ---------------------------------------------------------------------
 *  2) I2S MICROPHONE (INMP441) PINS
 * --------------------------------------------------------------------- */
#define I2S_MIC_SCK_PIN        41   /* BCLK  (SCK)         */
#define I2S_MIC_WS_PIN         42   /* WS / LRCLK          */
#define I2S_MIC_SD_PIN          2   /* DOUT / SD           */
#define I2S_MIC_L_R_TO_GND      1   /* INMP441 L/R -> GND  (left channel) */


/* ---------------------------------------------------------------------
 *  3) 8 OUTPUT GPIO PINS  (ye pins voice command se trigger honge)
 *
 *  Har GPIO ka:
 *      - pin number
 *      - naam (log me dikhega)
 *      - PWM enable ya nahi (true = LEDC PWM, false = simple ON/OFF)
 *
 *  Pin numbers ya naam BADALNE ke liye SIRF neeche wali array edit karo.
 * --------------------------------------------------------------------- */
#define NUM_OUTPUTS   8

typedef struct {
    int          pin;         /* GPIO number                   */
    const char  *name;        /* Friendly name (log/UART)      */
    int          pwm_enable;  /* 1 = PWM capable, 0 = ON/OFF   */
} output_cfg_t;

/*  Default pin mapping  (ESP32-S3 safe GPIOs, sab LEDC-PWM capable)  */
static const output_cfg_t OUTPUT_PINS[NUM_OUTPUTS] = {
    /*  idx   pin   name              PWM  */
    /*  0  */ {  4,  "LIGHT_1",         1  },
    /*  1  */ {  5,  "LIGHT_2",         1  },
    /*  2  */ {  6,  "FAN_1",           1  },
    /*  3  */ {  7,  "FAN_2",           1  },
    /*  4  */ { 15,  "RELAY_1",         1  },
    /*  5  */ { 16,  "RELAY_2",         1  },
    /*  6  */ { 17,  "AUX_1",           1  },
    /*  7  */ { 18,  "AUX_2",           1  },
};


/* ---------------------------------------------------------------------
 *  4) PWM (LEDC) SETTINGS
 * --------------------------------------------------------------------- */
#define PWM_FREQ_HZ          5000        /* 5 kHz                       */
#define PWM_RESOLUTION_BITS  10          /* 10-bit  (0..1023)           */
#define PWM_DEFAULT_DUTY     512         /* ~50% when "turn on"         */
#define PWM_STEP             128         /* Increase/Decrease step      */


/* ---------------------------------------------------------------------
 *  5) VOICE COMMANDS  ->  ACTION MAPPING
 *
 *  MultiNet7 (English, grapheme).  Aap phrase, pin index aur action
 *  yahan add / edit kar sakte ho.  ID unique honi chahiye (>0).
 *
 *  Actions:
 *     ACT_ON          -> GPIO HIGH  (ya PWM = default duty)
 *     ACT_OFF         -> GPIO LOW   (ya PWM = 0)
 *     ACT_TOGGLE      -> state flip
 *     ACT_PWM_UP      -> duty += PWM_STEP
 *     ACT_PWM_DOWN    -> duty -= PWM_STEP
 *     ACT_ALL_ON      -> saare pins ON     (pin_index ignore)
 *     ACT_ALL_OFF     -> saare pins OFF    (pin_index ignore)
 * --------------------------------------------------------------------- */
typedef enum {
    ACT_ON = 1,
    ACT_OFF,
    ACT_TOGGLE,
    ACT_PWM_UP,
    ACT_PWM_DOWN,
    ACT_ALL_ON,
    ACT_ALL_OFF,
} action_t;

typedef struct {
    int          id;          /* Unique >0                     */
    const char  *phrase;      /* Bolne wala phrase (English)   */
    action_t     action;      /* Kya karna hai                 */
    int          pin_index;   /* OUTPUT_PINS[] ka index (-1 = N/A) */
} voice_cmd_t;

#define NUM_COMMANDS  16

static const voice_cmd_t VOICE_COMMANDS[NUM_COMMANDS] = {
    /*  id    phrase                       action         pin_index */
    {   1,   "turn on light one",          ACT_ON,          0  },
    {   2,   "turn off light one",         ACT_OFF,         0  },
    {   3,   "turn on light two",          ACT_ON,          1  },
    {   4,   "turn off light two",         ACT_OFF,         1  },
    {   5,   "turn on fan one",            ACT_ON,          2  },
    {   6,   "turn off fan one",           ACT_OFF,         2  },
    {   7,   "turn on fan two",            ACT_ON,          3  },
    {   8,   "turn off fan two",           ACT_OFF,         3  },
    {   9,   "turn on relay one",          ACT_ON,          4  },
    {  10,   "turn off relay one",         ACT_OFF,         4  },
    {  11,   "turn on relay two",          ACT_ON,          5  },
    {  12,   "turn off relay two",         ACT_OFF,         5  },
    {  13,   "all on",                     ACT_ALL_ON,     -1  },
    {  14,   "all off",                    ACT_ALL_OFF,    -1  },
    {  15,   "increase speed",             ACT_PWM_UP,      2  },   /* FAN_1 default */
    {  16,   "decrease speed",             ACT_PWM_DOWN,    2  },
};


/* ---------------------------------------------------------------------
 *  6) MISC
 * --------------------------------------------------------------------- */
#define LOG_TAG_APP     "APP"
#define LOG_TAG_VOICE   "VOICE"
#define LOG_TAG_GPIO    "GPIO"
