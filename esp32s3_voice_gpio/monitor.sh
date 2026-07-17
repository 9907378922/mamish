#!/usr/bin/env bash
# ============================================================
#  monitor.sh  --  Serial log dekhne ke liye
# ============================================================
source "$HOME/.pio-venv/bin/activate"
cd "$(dirname "$0")"
echo "Nikalne ke liye:  Ctrl + C"
pio device monitor --baud 115200
