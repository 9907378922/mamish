# 📘 Step-by-Step Guide — ESP32-S3 Offline Voice → 8 GPIO

Ye guide bilkul **zero se** shuru karke — software install se lekar,
wiring, flash, aur pin/naam change karne tak — sab kuch cover karti hai.
Total time: pehli baar **~30-40 minute** (mostly install + build).

---

## STEP 1 — Zaruri Software Install karo (ek baar)

### 1.1 VS Code install karo
Windows / Mac / Linux — kisi bhi PC pe:
- Website: https://code.visualstudio.com
- Download → Install (default settings)

### 1.2 PlatformIO extension install karo
1. VS Code kholo
2. Left sidebar me **Extensions** icon (chaar squares wala) click karo — ya `Ctrl+Shift+X`
3. Search box me likho: **`PlatformIO IDE`**
4. Espressif nahi — **PlatformIO** publisher wala install karo
5. Install button click karo → wait karo (~2-3 min, niche status bar me “Installing PlatformIO Core” dikhega)
6. Ho jaye to VS Code **restart** karo (jab wo bole)

### 1.3 USB Driver install karo (Windows users)
ESP32-S3 board USB me plug karke Device Manager kholo:
- Agar **"CP210x"** ya **"CH340"** dikhta hai → driver already hai ✅
- Agar **"Unknown device"** → driver install karo:
  - CP2102 chip: https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers
  - CH340 chip: https://www.wch-ic.com/downloads/CH341SER_ZIP.html
- Install ke baad USB nikaal ke wapas laga do

> Mac / Linux users: koi driver zarurat nahi, plug-and-play.

---

## STEP 2 — Firmware Project Open karo

1. `esp32s3_voice_gpio` folder apne PC me copy karo (ya zip download karke extract karo)
2. VS Code me: `File → Open Folder…` → **`esp32s3_voice_gpio`** folder select karo
3. Pehli baar khulne pe VS Code niche corner me PlatformIO ka **"Loading…"** dikhayega
4. **5-10 minute wait karo** — PlatformIO khud-ba-khud:
   - ESP-IDF framework download karega (~500 MB)
   - `esp-sr` component pull karega (WakeNet + MultiNet models)
   - Toolchain configure karega
5. Jab bottom bar me **✔️ ✗ 🏠 🔌** icons appear ho jayen — ready ho gaya

> **Tip:** Internet fast hona chahiye pehli baar. Baad me sab offline chalega.

---

## STEP 3 — Hardware Wiring karo

### 3.1 INMP441 Microphone se ESP32-S3

Wires ko is table ke hisaab se connect karo:

| INMP441 pin | ESP32-S3 pin | Kya hai |
|:---:|:---:|:---|
| **VDD** | **3V3** | Power (⚠️ 5V nahi!) |
| **GND** | **GND** | Ground |
| **L/R** | **GND** | Left channel select |
| **WS**  | **GPIO 42** | Word-select clock |
| **SCK** | **GPIO 41** | Bit clock |
| **SD**  | **GPIO 2**  | Data (mic → ESP) |

Wiring diagram (text):
```
   INMP441                         ESP32-S3-N8R2
   +-------+                       +----------+
   |  VDD  |----------- 3V3 -------|          |
   |  GND  |----------- GND -------|          |
   |  L/R  |----------- GND -------|          |
   |  WS   |----------- GPIO 42 ---|          |
   |  SCK  |----------- GPIO 41 ---|          |
   |  SD   |----------- GPIO 2  ---|          |
   +-------+                       +----------+
```

### 3.2 8 Output Devices (LED / Relay / MOSFET)

Testing ke liye pehle **LEDs (+220Ω resistor)** laga lo — safe rahega:

| Idx | GPIO | Purpose |  Wiring |
|:---:|:---:|:---|:---|
| 0 | **GPIO 4**  | LIGHT_1 | LED anode → 220Ω → GPIO 4  → LED cathode → GND |
| 1 | **GPIO 5**  | LIGHT_2 | LED + 220Ω → GPIO 5  → GND |
| 2 | **GPIO 6**  | FAN_1   | LED + 220Ω → GPIO 6  → GND |
| 3 | **GPIO 7**  | FAN_2   | LED + 220Ω → GPIO 7  → GND |
| 4 | **GPIO 15** | RELAY_1 | LED + 220Ω → GPIO 15 → GND |
| 5 | **GPIO 16** | RELAY_2 | LED + 220Ω → GPIO 16 → GND |
| 6 | **GPIO 17** | AUX_1   | LED + 220Ω → GPIO 17 → GND |
| 7 | **GPIO 18** | AUX_2   | LED + 220Ω → GPIO 18 → GND |

> ⚠️ **Relay module** ya AC load kabhi bhi seedha GPIO se mat jodo. 3V3-triggered opto-isolated relay module ya MOSFET use karo.

### 3.3 Final check karo
- INMP441 3V3 me hai (5V pe jal jayega)
- ESP32-S3 ka `GND` common hai — dono LED aur mic ka GND same rail pe
- USB cable **data-capable** ho (charging-only nahi)

---

## STEP 4 — First Build (compile)

1. USB cable se ESP32-S3 ko PC se connect karo
2. VS Code me bottom bar dekho — chhote icons:
   ```
   [ 🏠 ] [ ✔️ Build ] [ ➡️ Upload ] [ 🗑 Clean ] [ 🔌 Monitor ] [ ⏱ Terminal ]
   ```
3. **✔️ Build** icon pe click karo (ya `Ctrl+Alt+B`)
4. Terminal me build shuru hoga — **pehli baar 5-10 minute lagenge** (baad me 30 sec)
5. Success hone pe niche **`SUCCESS`** aur `.pio/build/esp32-s3-n8r2/firmware.bin` create hoga

### Agar build fail ho jaye:
| Error | Fix |
|---|---|
| `esp-sr not found` | Internet check karo → `Ctrl+Alt+B` dobara |
| `Python not found` | PlatformIO reinstall karo |
| `partition too small` | `partitions.csv` verify karo — 3M app + 4M model |
| Sab kuch stuck | VS Code close → `.pio` folder delete → dobara open |

---

## STEP 5 — Flash / Upload karo board pe

1. USB me board connected hai — confirm karo
2. Bottom bar me **➡️ Upload** click karo (ya `Ctrl+Alt+U`)
3. Terminal me dikhega:
   ```
   Auto-detected port: /dev/ttyUSB0  (or  COM4)
   Connecting......
   Writing at 0x00010000... (10 %)
   Writing at 0x00020000... (25 %)
   ...
   Hash of data verified.
   Leaving...
   Hard resetting via RTS pin...
   ============ [SUCCESS] ============
   ```
4. Agar `Connecting.....___....___` me atak jaye:
   - Board ke **BOOT** button dabaye rakho
   - Ek baar **RESET** dabao aur chhod do
   - Phir **BOOT** button chhod do
   - Upload dobara try karo

Pehli baar upload ke baad model partition bhi flash ho jayega (~4 MB), thoda time lagta hai.

---

## STEP 6 — Test karo (Serial Monitor)

1. Bottom bar me **🔌 Monitor** click karo (`Ctrl+Alt+S`)
2. Terminal me kuch aisa dikhega:
   ```
   I (450)  APP: === ESP32-S3 Offline Voice -> 8 GPIO ===
   I (452)  GPIO: Init pin=4   name=LIGHT_1     pwm=1
   I (453)  GPIO: Init pin=5   name=LIGHT_2     pwm=1
   ...
   I (890)  APP: I2S mic ready (SCK=41 WS=42 SD=2)
   I (1200) APP: Loaded 2 model(s) from flash
   I (1210) APP:   model[0] = wn9_hiesp
   I (1220) APP:   model[1] = mn7_en
   I (1300) APP: Loaded 16 commands into MultiNet
   I (1400) APP: >>>>>>  Say wake word: 'Hi ESP'  <<<<<<
   ```
3. Ab **saaf** aawaz me bolo: **"Hi ESP"** (mic ke 20-30 cm door se)
4. Detect hote hi:
   ```
   I (…) APP: * Wake word detected. Listening for command...
   ```
5. **2 second ke andar** command bolo, jaise: **"turn on light one"**
6. Terminal dikhayega:
   ```
   I (…) APP:  * Recognized id=1 'turn on light one' prob=0.95
   I (…) GPIO: MATCH: id=1  phrase='turn on light one'
   I (…) GPIO: LIGHT_1 -> ON
   ```
   Aur **GPIO 4 wali LED jal jayegi** 🎉

### Testing sequence recommend:
```
"Hi ESP"  →  "turn on light one"      (LED on GPIO 4 ON)
"Hi ESP"  →  "turn on fan one"        (LED on GPIO 6 ON @ 50%)
"Hi ESP"  →  "increase speed"         (GPIO 6 brighter)
"Hi ESP"  →  "increase speed"         (aur brighter)
"Hi ESP"  →  "all off"                (saari LEDs off)
"Hi ESP"  →  "all on"                 (saari LEDs on)
```

---

## STEP 7 — Baad me pins ya naam change karna

Ye sabse important part hai — **firmware milne ka poora point yahi tha**.

### Example: GPIO 4 ko GPIO 8 karna hai, aur "LIGHT_1" ka naam "BEDROOM_LIGHT" karna hai

1. VS Code me file kholo: **`main/config.h`**
2. Line dhundo:
   ```c
   /*  0  */ {  4,  "LIGHT_1",         1  },
   ```
3. Edit karke bana do:
   ```c
   /*  0  */ {  8,  "BEDROOM_LIGHT",   1  },
   ```
4. File save karo (`Ctrl+S`)
5. **➡️ Upload** click karo — 30 sec me flash ho jayega
6. Bas! Ab GPIO 8 wale pin pe voice command chalega, aur log me `BEDROOM_LIGHT -> ON` dikhega.

### Example: Nayi voice command add karni hai — "party mode" bolne pe saare LEDs ON

1. `main/config.h` me `VOICE_COMMANDS[]` array me new row add karo:
   ```c
   {  17,   "party mode",                 ACT_ALL_ON,     -1  },
   ```
2. Upar `#define NUM_COMMANDS  16` ko badalo:
   ```c
   #define NUM_COMMANDS  17
   ```
3. Save → **Upload** → test:
   ```
   "Hi ESP"  →  "party mode"      →  saare LEDs ON
   ```

### Example: PWM disable karke plain digital ON/OFF chahiye GPIO 15 pe

1. Ye line dhundo:
   ```c
   /*  4  */ { 15,  "RELAY_1",         1  },
   ```
2. Last `1` ko `0` kar do:
   ```c
   /*  4  */ { 15,  "RELAY_1",         0  },
   ```
3. Save → Upload. Ab GPIO 15 pure digital ON/OFF karega, PWM nahi.

### Example: Wake word "Hi ESP" ki jagah "Alexa" karna

File kholo: **`sdkconfig.defaults`**

Ye line comment karo aur `alexa` wali enable karo:
```
# CONFIG_SR_WN_WN9_HIESP=y
CONFIG_SR_WN_WN9_ALEXA=y
```
Save → **Clean → Build → Upload** (wake word change karne pe **Clean** zaroor karo).

---

## STEP 8 — Common Issues aur Fix

| Problem | Kaaran | Fix |
|---|---|---|
| Wake word detect hi nahi hota | Mic wiring galat / L-R pin GND pe nahi | Wiring dobara check karo, close se boliye |
| Command reliably nahi pakadta | Background noise / accent | Saaf-saaf bolo, mic 30 cm ke andar |
| Board reboot loop | PSRAM detect nahi ho rahi | `sdkconfig.defaults` me `SPIRAM_MODE_QUAD=y` verify |
| Upload fail — port not found | Driver nahi laga | Step 1.3 dobara |
| Upload fail — connecting stuck | Board bootloader mode me nahi | BOOT dabaye rakho + RESET press, phir upload |
| `esp_srmodel_init failed` | Model partition flash nahi hui | Full erase + upload: `pio run -t erase && pio run -t upload` |
| Compile "esp-sr not found" | Internet band tha pehli baar | Internet on karke `.pio` delete → rebuild |

---

## STEP 9 — Directory Reference

```
esp32s3_voice_gpio/
├── platformio.ini             ← PlatformIO settings (usually don't touch)
├── CMakeLists.txt             ← ESP-IDF entry (don't touch)
├── sdkconfig.defaults         ← Wake word aur PSRAM config
├── partitions.csv             ← Flash memory layout
├── README.md                  ← Overview
├── STEP_BY_STEP_GUIDE.md      ← Ye file (aap yahan ho)
└── main/
    ├── CMakeLists.txt         ← Build rules (don't touch)
    ├── idf_component.yml      ← esp-sr dependency (don't touch)
    ├── config.h               ← 🔧 EDIT: pins, names, commands
    ├── gpio_ctrl.h            ← Public API
    ├── gpio_ctrl.c            ← PWM + GPIO driver
    └── app_main.c             ← Voice pipeline
```

**90% cases me sirf `main/config.h` edit karna hoga.**

---

## STEP 10 — Quick Cheat Sheet 🎯

```
┌────────────────────────────────────────────────┐
│  ROZ ke workflow                                │
├────────────────────────────────────────────────┤
│  1. main/config.h  edit karo                    │
│  2. Ctrl+S       (save)                         │
│  3. Ctrl+Alt+U   (upload = build+flash)         │
│  4. Ctrl+Alt+S   (serial monitor open)          │
│  5. "Hi ESP"  →  command bolo                   │
└────────────────────────────────────────────────┘
```

Bas itna hi! Ab aap master ho 😎

Koi bhi issue aaye — README.md ka Troubleshooting section dekho, ya
serial monitor ka full log dobara le ke share karna, main help karunga.
