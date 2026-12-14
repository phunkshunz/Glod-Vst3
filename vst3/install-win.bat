@echo off
setlocal enabledelayedexpansion

echo =========================================
echo   GLOD VST3 - Windows Installer
echo =========================================
echo.

:: Check for Administrator privileges, auto-elevate if needed
net session >nul 2>&1
if %errorlevel% neq 0 (
    echo Begar administratorrattigheter...
    powershell -Command "Start-Process '%~f0' -Verb RunAs"
    exit /b
)

set "SCRIPT_DIR=%~dp0"
set "SRC=%SCRIPT_DIR%GLOD.vst3"
set "DEST_DIR=%CommonProgramFiles%\VST3"
set "DEST=%DEST_DIR%\GLOD.vst3"

if not exist "%SRC%" (
    echo FEL: Hittade inte GLOD.vst3 i samma mapp som denna bat-fil!
    echo Se till att install-win.bat ligger bredvid GLOD.vst3.
    echo.
    pause
    exit /b 1
)

if not exist "%DEST_DIR%" mkdir "%DEST_DIR%"
if exist "%DEST%" rmdir /s /q "%DEST%"

xcopy /E /I /Y "%SRC%" "%DEST%" >nul
if %errorlevel% neq 0 (
    echo FEL: Kopieringen misslyckades. Kontrollera rattigheter.
    pause
    exit /b 1
)

echo KLART! GLOD.vst3 installerades i:
echo   %DEST%
echo.
echo Starta om din DAW eller gor en Rescan av VST3-mappen.
echo.
pause
