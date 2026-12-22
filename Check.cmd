@echo off
cd /d "%~dp0"
call "%ProgramFiles%\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" || exit /b 1
if not exist obj mkdir obj
cl /nologo /EHsc /std:c++17 /utf-8 /Foobj\ /Feobj\Check.exe Check.cpp CircuitPreview.cpp || exit /b 1
obj\Check.exe
if /I not "%1"=="auto" pause
