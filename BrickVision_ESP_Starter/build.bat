@echo off
setlocal
where cl >nul 2>nul
if errorlevel 1 (
  echo Open "x64 Native Tools Command Prompt for VS 2022" first.
  pause
  exit /b 1
)
cl /nologo /EHsc /std:c++17 /O2 main.cpp /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib dwmapi.lib /OUT:BrickVision.exe
if errorlevel 1 pause
