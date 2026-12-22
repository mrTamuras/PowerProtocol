@echo off
cd /d "%~dp0bin\Release"
if not exist assets\fonts mkdir assets\fonts
if not exist assets\fonts\arial.ttf copy /y "%WINDIR%\Fonts\arial.ttf" assets\fonts\arial.ttf >nul
start "" PowerProtocol.exe
