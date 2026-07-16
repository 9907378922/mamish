# ESP32-S3 Offline Voice → 8 GPIO Firmware

Fully **offline** voice-controlled 8-channel GPIO / PWM controller for
**ESP32-S3-WROOM-1 N8R2** (8 MB flash, 2 MB PSRAM) using Espressif's
**ESP-SR** (WakeNet + MultiNet7).

- Wake word: **"Hi ESP"** (built-in, changeable)
- 8 output GPIOs, sab **PWM (LEDC) capable**
- Voice commands, GPIO pins, aur pin names sirf **`main/config.h`** me change karke rebuild kar do
- Sab kuch **offline** — WiFi / Internet ki koi zarurat nahi
- Mic: **INMP441** (I2S)

---

## 1. Hardware wiring

### INMP441 microphone (I2S)
| INMP441 | ESP32-S3 GPIO | Description |
|---|---|---|
| VDD | 3V3 | Power |
| GND | GND | Ground |
| L/R | GND | Left channel |
| WS  | **GPIO 42** | Word-select / LRCLK |
| SCK | **GPIO 41** | Bit clock |
| SD  | **GPIO 2**  | Serial data (mic → ESP) |

### 8 output pins (default)
| Idx | GPIO | Default name | PWM |
|---|---|---|---|
| 0 | 4  | LIGHT_1  | ✅ |
| 1 | 5  | LIGHT_2  | ✅ |
| 2 | 6  | FAN_1    | ✅ |
| 3 | 7  | FAN_2    | ✅ |
| 4 | 15 | RELAY_1  | ✅ |
| 5 | 16 | RELAY_2  | ✅ |
| 6 | 17 | AUX_1    | ✅ |
| 7 | 18 | AUX_2    | ✅ |

> ⚠️ Relays / high-current loads MOSFET ya opto-isolated relay module ke through drive karo. GPIO se seedha nahi.

---

## 2. Default voice commands
Wake word bolne ke baad koi ek command:

```
"turn on light one"       "turn off light one"
"turn on light two"       "turn off light two"
"turn on fan one"         "turn off fan one"
"turn on fan two"         "turn off fan two"
"turn on relay one"       "turn off relay one"
"turn on relay two"       "turn off relay two"
"all on"                  "all off"
"increase speed"          "decrease speed"   (FAN_1 PWM)
```

---

## 3. Build & Flash

### Option A — PlatformIO (VS Code, recommended)
1. VS Code me **PlatformIO** extension install karo.
2. `File → Open Folder…` → is folder ko open karo.
3. Board USB me lagao, VS Code niche wale bar me:
   - ✔️ **Build**  (pehli baar ~5-10 min — models flash me pack honge)
   - ➡️ **Upload**
   - 🔌 **Monitor**  (115200 baud)

### Option B — ESP-IDF CLI
```bash
# ESP-IDF v5.1 or later required
idf.py set-target esp32s3
idf.py menuconfig     # (optional, wake word / commands GUI)
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

Pehli baar build me `esp-sr` component automatically download ho jayega
(via `main/idf_component.yml`).

---

## 4. Customization (baad me pins / naam / commands change karna)

**Sab kuch ek file me:** [`main/config.h`](main/config.h)

### 4.1 Pin number ya naam change karna
```c
static const output_cfg_t OUTPUT_PINS[NUM_OUTPUTS] = {
    { 4,  "LIGHT_1", 1 },   // <-- pin 4 ko  8  me change karna hai to yahin edit karo
    { 5,  "LIGHT_2", 1 },
    ...
};
```
Bas number ya string change karo → **Build → Upload**.

### 4.2 PWM disable karna (simple ON/OFF chahiye)
Us row me last field `1` ki jagah `0` kar do:
```c
{ 15, "RELAY_1", 0 },  // ab plain digital, no PWM
```

### 4.3 Voice commands change / add karna
```c
static const voice_cmd_t VOICE_COMMANDS[NUM_COMMANDS] = {
    { 1, "switch on the bedroom light", ACT_ON,  0 },
    { 2, "kitchen fan slow",            ACT_PWM_DOWN, 2 },
    ...
};
```
- English phrases (MultiNet7 grapheme).
- `id` unique aur `>0` rakho.
- `NUM_COMMANDS` ko rows ki count ke barabar rakhna.

### 4.4 Wake word change karna
`sdkconfig.defaults` me change karo:
```
# CONFIG_SR_WN_WN9_HIESP=y     <- ye comment
CONFIG_SR_WN_WN9_ALEXA=y       <- ya jo chahiye
```
Available: `wn9_hiesp`, `wn9_alexa`, `wn9_jarvis`, `wn9_hilexin`.
Ya `idf.py menuconfig → ESP Speech Recognition → Select wake words`.

> Custom wake word (jaise "Dr Dell") banane ke liye Espressif ki
> [Custom Wake Word service](https://docs.espressif.com/projects/esp-sr/en/latest/esp32s3/wake_word_engine/README.html)
> use karke `.wav` submit karo → model file mil jayegi → project me replace.

### 4.5 Mic pins change karna
`config.h`:
```c
#define I2S_MIC_SCK_PIN  41
#define I2S_MIC_WS_PIN   42
#define I2S_MIC_SD_PIN    2
```

---

## 5. File structure
```
esp32s3_voice_gpio/
├── platformio.ini          # PlatformIO config
├── CMakeLists.txt          # ESP-IDF project entry
├── sdkconfig.defaults      # Flash/PSRAM/ESP-SR defaults
├── partitions.csv          # 3M app + 4M model partition
├── README.md
└── main/
    ├── CMakeLists.txt
    ├── idf_component.yml   # pulls esp-sr component
    ├── config.h            #  <<< USER-EDITABLE  (pins, names, commands)
    ├── gpio_ctrl.h / .c    # 8-ch GPIO + LEDC PWM driver
    └── app_main.c          # Voice pipeline (WakeNet → MultiNet → GPIO)
```

---

## 6. How it works
```
INMP441 (16 kHz mono)
      │  I2S  (32-bit -> 16-bit)
      ▼
   AFE  (noise-suppression, VAD)
      │
      ▼
  WakeNet9  ── "Hi ESP" ──► state = LISTEN
      │
      ▼
  MultiNet7 ── matched command_id ──► gpio_ctrl_handle_command_id()
                                             │
                                             ▼
                                    GPIO / LEDC PWM update
```

Voice task pinned to core 1, ~8 KB stack.
Sab kuch RAM/PSRAM me chalta hai, koi network required nahi.

---

## 7. Troubleshooting
| Problem | Fix |
|---|---|
| `esp_srmodel_init failed` | `partitions.csv` flash nahi hui; `idf.py partition-table-flash` ya PIO me full erase → flash. |
| Wake word detect nahi hota | Mic wiring check, L/R → GND confirm, mic ke 20 cm ke andar boliye. |
| Commands miss ho rahe | Commands ko English me spashṭ boliye; ek command me 3-6 words rakhiye. |
| Board reboot loop | PSRAM detect nahi hui — `sdkconfig.defaults` me `CONFIG_SPIRAM_MODE_QUAD=y` verify karo. |
| Compile error `esp-sr not found` | Internet on karke rebuild — `main/idf_component.yml` se auto-download hota hai. |

---

## 8. License
MIT — free to use / modify.
