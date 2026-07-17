@echo off
REM ============================================================
REM   MONITOR.bat  --  Serial log dekhne ke liye
REM   Firmware ki live output aur voice recognition dekh sakte ho
REM ============================================================
setlocal
title ESP32-S3 Voice Firmware - Serial Monitor

echo.
echo ==============================================
echo   ESP32-S3 Voice Firmware  -  Serial Monitor
echo ==============================================
echo.
echo   Nikalne ke liye:  Ctrl + C
echo.

cd /d "%~dp0"

python -m platformio device monitor --baud 115200
pause
