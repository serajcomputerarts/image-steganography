@echo off
echo ================================================
echo    Compiling Image Steganography Tool
echo ================================================
echo.

:: Check if g++ is available
where g++ >nul 2>nul
if errorlevel 1 (
    echo [ERROR] g++ not found!
    echo.
    echo Please install MinGW-w64:
    echo https://sourceforge.net/projects/mingw-w64/
    echo.
    echo Or install via chocolatey:
    echo   choco install mingw
    echo.
    pause
    exit /b 1
)

:: Display compiler version
echo Compiler version:
g++ --version | findstr "g++"
echo.

:: Clean previous build
if exist stego.exe (
    echo Cleaning previous build...
    del stego.exe
)

:: Compile
echo Compiling...
echo.
g++ -std=c++11 -Iinclude -o stego.exe src\main.cpp src\ImageSteganography.cpp src\CommandLineInterface.cpp -static-libgcc -static-libstdc++

:: Check compilation result
if errorlevel 1 (
    echo.
    echo ================================================
    echo [ERROR] Compilation failed!
    echo ================================================
    echo.
    echo Common issues:
    echo 1. Make sure all source files exist in src\ folder
    echo 2. Make sure STB headers exist in include\ folder
    echo 3. Check for syntax errors in source files
    echo.
    pause
    exit /b 1
)

:: Success
echo.
echo ================================================
echo [SUCCESS] Compilation successful!
echo ================================================
echo.
echo Executable created: stego.exe
echo File size: 
dir stego.exe | findstr "stego.exe"
echo.
echo ================================================
echo Usage Examples:
echo ================================================
echo.
echo Hide a message:
echo   stego.exe hide input.jpg output.jpg "Your secret message"
echo.
echo Extract a message:
echo   stego.exe extract output.jpg
echo.
echo Display image info:
echo   stego.exe info input.jpg
echo.
echo ================================================
pause