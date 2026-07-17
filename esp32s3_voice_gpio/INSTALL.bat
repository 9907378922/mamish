@echo off
REM ============================================================
REM   INSTALL.bat  --  Ek baar chalayenge (one-time setup)
REM   Python + PlatformIO Core install karega
REM   VS Code ki zarurat NAHI
REM ============================================================
setlocal
title ESP32-S3 Voice Firmware - Installer

echo.
echo ==============================================
echo   ESP32-S3 Voice Firmware  -  Installer
echo ==============================================
echo.

REM --- 1. Python check ---
where python >nul 2>&1
if errorlevel 1 (
    echo [!] Python nahi mila.
    echo     Kripya install kare:  https://www.python.org/downloads/
    echo     Install karte waqt "Add Python to PATH" ka checkbox tick karna NA bhoole.
    echo.
    pause
    exit /b 1
)
echo [OK] Python mil gaya.
python --version

REM --- 2. Pip upgrade ---
echo.
echo [*] pip upgrade kar rahe hain...
python -m pip install --upgrade pip --quiet

REM --- 3. PlatformIO Core install ---
echo.
echo [*] PlatformIO Core install ho raha hai... (5-10 min lag sakte hain)
python -m pip install --upgrade platformio --quiet
if errorlevel 1 (
    echo [X] PlatformIO install fail hua.
    pause
    exit /b 1
)

REM --- 4. Verify ---
echo.
python -m platformio --version
if errorlevel 1 (
    echo [X] PlatformIO ki verification fail hui.
    pause
    exit /b 1
)

echo.
echo ==============================================
echo   Installation POORA!
echo ==============================================
echo.
echo   Ab aap board USB me lagakar    FLASH.bat    double-click karein.
echo.
pause
