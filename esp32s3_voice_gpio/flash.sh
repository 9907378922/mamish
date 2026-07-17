#!/usr/bin/env bash
# ============================================================
#  flash.sh  --  Build + upload to board
# ============================================================
set -e

echo ""
echo "=============================================="
echo "  ESP32-S3 Voice Firmware  -  FLASH"
echo "=============================================="
echo ""

if [ ! -d "$HOME/.pio-venv" ]; then
    echo "[X] Pehle    bash install.sh    chalao."
    exit 1
fi
source "$HOME/.pio-venv/bin/activate"

cd "$(dirname "$0")"

echo "[*] Build + Upload shuru..."
pio run --target upload

echo ""
echo "=============================================="
echo "  Firmware SUCCESSFULLY upload ho gaya!"
echo "=============================================="
echo ""
echo "  Ab chalao:   bash monitor.sh"
echo '  Phir bolo:   "Hi ESP"  -->  "turn on light one"'
echo ""
