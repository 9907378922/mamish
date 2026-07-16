# PRD — ESP32-S3 Offline Voice → 8 GPIO Firmware

## Problem statement (original)
> 8 gpio ko triger karna hai voice project hai offline esp32 s3 n8r2 psras
> wala board hai kya mujhe firmware milega jo pins ka naam change kar saku baad me

## User choices (locked)
- Board: ESP32-S3-WROOM-1 **N8R2** (8 MB flash, 2 MB PSRAM)
- Mic: **INMP441** (I2S)
- Wake word: **"Hi ESP"** (built-in `wn9_hiesp`)
- Offline only — no WiFi / cloud
- 8 outputs, all PWM-capable, names/pins editable later
- Framework: PlatformIO + ESP-IDF (auto-fetches `esp-sr`)

## Delivered (v1)
- Complete ESP-IDF firmware in `/app/esp32s3_voice_gpio/`
- Pipeline: INMP441 → I2S → AFE → WakeNet9 (Hi ESP) → MultiNet7 EN → GPIO/LEDC
- 8 outputs on GPIO 4,5,6,7,15,16,17,18 (all PWM, 5 kHz / 10-bit)
- 16 default voice commands (turn on/off × 6 devices + all on/off + speed up/down)
- `main/config.h` — single-source-of-truth for pins, names, PWM flags, commands
- Full README with wiring, build, flash, customization instructions

## Files
```
esp32s3_voice_gpio/
├── platformio.ini
├── CMakeLists.txt
├── sdkconfig.defaults       (PSRAM + wake word config)
├── partitions.csv           (3M app + 4M model partition)
├── README.md
└── main/
    ├── CMakeLists.txt
    ├── idf_component.yml    (pulls espressif/esp-sr)
    ├── config.h             (USER-EDITABLE)
    ├── gpio_ctrl.c/.h       (8× GPIO + LEDC PWM)
    └── app_main.c           (voice pipeline)
```

## Backlog / P1
- Web UI (WiFi AP mode) to edit pins & commands without recompile
- BLE control fallback
- MQTT / Home Assistant bridge (optional online mode)
- Custom wake word (Espressif service integration guide)
- State persistence in NVS across reboot
- OTA update

## Testing
- Firmware is embedded (target hardware needed). Static-only review here.
- Recommended user validation: flash to board → speak "Hi ESP" → speak command → observe log + GPIO.

## Date
- 2026-01 — v1 firmware delivered
