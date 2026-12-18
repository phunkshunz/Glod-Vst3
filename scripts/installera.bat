@echo off
rem Installerar pluginen i den har mappen pa Windows. Dubbelklicka pa filen.
rem Plugin-mappen for VST3 kraver administrator, sa filen ber om det sjalv.
set "NAMN=NAMN"

net session >nul 2>&1
if errorlevel 1 (
  powershell -NoProfile -Command "Start-Process -Verb RunAs -FilePath '%~f0'"
  exit /b
)

cd /d "%~dp0"
set "DEST=%CommonProgramFiles%\VST3"
if not exist "%DEST%" mkdir "%DEST%"
if exist "%DEST%\%NAMN%.vst3" rmdir /s /q "%DEST%\%NAMN%.vst3"
xcopy "%NAMN%.vst3" "%DEST%\%NAMN%.vst3\" /e /i /y /q >nul

if errorlevel 1 (
  echo.
  echo Nagot gick fel. Packade du upp zip-filen forst? Hogerklicka pa zip-filen och valj "Extrahera alla".
  pause
  exit /b 1
)

echo.
echo Klart! %NAMN% ligger nu i:
echo   %DEST%
echo Starta om din DAW, eller sok efter nya plugins.
echo.
pause
