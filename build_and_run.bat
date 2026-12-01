@echo off
cd /d "%~dp0"
set PATH=C:\msys64\mingw64\bin;%PATH%
echo Compiling Sky Defender: Kryptonian Reef...
g++ -std=c++17 src/*.cpp -Iinclude -o SkyDefender.exe -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
if errorlevel 1 (
    echo.
    echo Build failed! Check the error messages above.
    pause
    exit /b 1
)
echo Build successful! Launching SkyDefender.exe...
SkyDefender.exe
pause
