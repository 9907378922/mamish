@echo off
REM ============================================================
REM   FLASH.bat  --  Board pe firmware upload karta hai
REM   Bas double-click karo!
REM ============================================================
setlocal
title ESP32-S3 Voice Firmware - Flash

echo.
echo ==============================================
echo   ESP32-S3 Voice Firmware  -  FLASH
echo ==============================================
echo.
echo   Ye kaam kar raha hai:
echo     1. Firmware compile
echo     2. Board USB port dhoondh raha hai
echo     3. Board pe upload
echo.
echo   Sunishchit karo:
echo     [*] Board USB se laga hua hai
echo     [*] Cable "data cable" hai (charging-only nahi)
echo.

cd /d "%~dp0"

python -m platformio --version >nul 2>&1
if errorlevel 1 (
    echo [X] PlatformIO nahi mila.
    echo     Pehle INSTALL.bat double-click karo.
    pause
    exit /b 1
)

echo [*] Build + Upload shuru...
echo.
python -m platformio run --target upload
set RET=%errorlevel%

echo.
if %RET% NEQ 0 (
    echo ==============================================
    echo   [X] Upload FAIL hua!
    echo ==============================================
    echo   Common fixes:
    echo     - BOOT button dabaye rakho, RESET press aur chhodo,
    echo       phir FLASH.bat dobara double-click karo.
    echo     - USB cable badalke dekho (data cable chahiye).
    echo     - Windows Device Manager me COM port dikh raha hai?
    echo     - Driver install: CP210x / CH340 (README dekho).
    echo.
    pause
    exit /b 1
)

echo ==============================================
echo   Firmware SUCCESSFULLY upload ho gaya!
echo ==============================================
echo.
echo   Ab   MONITOR.bat   double-click karo,
echo   phir bolo:    "Hi ESP"   --^>   "turn on light one"
echo.
pause
