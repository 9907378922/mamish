#!/usr/bin/env bash
# ============================================================
#  install.sh  --  Mac / Linux one-time installer
#  Terminal me chalao:   bash install.sh
# ============================================================
set -e

echo ""
echo "=============================================="
echo "  ESP32-S3 Voice Firmware  -  Installer"
echo "=============================================="
echo ""

# --- 1. Python check ---
if ! command -v python3 >/dev/null 2>&1; then
    echo "[X] python3 nahi mila."
    echo "    Mac : brew install python3"
    echo "    Linux (Debian/Ubuntu): sudo apt install python3 python3-pip python3-venv"
    exit 1
fi
echo "[OK] $(python3 --version)"

# --- 2. Venv banao (system pollution na ho) ---
if [ ! -d "$HOME/.pio-venv" ]; then
    echo "[*] Ek naya python venv banaya ja raha hai..."
    python3 -m venv "$HOME/.pio-venv"
fi
source "$HOME/.pio-venv/bin/activate"

# --- 3. Install PlatformIO ---
echo "[*] PlatformIO Core install ho raha hai... (5-10 min lag sakte hain)"
pip install --upgrade pip --quiet
pip install --upgrade platformio --quiet

# --- 4. Verify ---
pio --version

# --- 5. USB permissions (Linux only) ---
if [[ "$OSTYPE" == "linux-gnu"* ]]; then
    echo ""
    echo "[*] Linux users:  serial port ke liye group add karo:"
    echo "    sudo usermod -a -G dialout \$USER"
    echo "    (ek baar logout-login karna hoga)"
fi

echo ""
echo "=============================================="
echo "  Installation POORA!"
echo "=============================================="
echo ""
echo "  Ab board USB me lagao aur chalao:"
echo "      bash flash.sh"
echo ""
