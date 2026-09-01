@echo off
REM MaxRegner UI - Windows Build Script
REM Ultra Edition Build System

echo ==========================================
echo MaxRegner UI - Windows Build Script
REM ==========================================
echo.

REM Configuration
set PROJECT_NAME=MaxRegnerUI
set PROJECT_FILE=MaxRegnerUI.pro
set BUILD_DIR=_Build_Windows
set OUTPUT_DIR=_Output

REM Colors for output (Windows)
set RED=^<ESC^[31m
set GREEN=^<ESC^[32m
set YELLOW=^<ESC^[33m
set BLUE=^<ESC^[34m
set NC=^<ESC^[0m

REM Check if we're in the right directory
if not exist "%PROJECT_FILE%" (
    echo Error: %PROJECT_FILE% not found!
    echo Please run this script from the SP-Flash-Tool-src directory
    pause
    exit /b 1
)

REM Create build directory
if not exist "%BUILD_DIR%" (
    echo Creating build directory: %BUILD_DIR%
    mkdir "%BUILD_DIR%"
)

REM Create output directory
if not exist "%OUTPUT_DIR%" (
    echo Creating output directory: %OUTPUT_DIR%
    mkdir "%OUTPUT_DIR%"
)

REM Check for qmake
where qmake >nul 2>&1
if %ERRORLEVEL% neq 0 (
    echo Error: qmake not found!
    echo Please install Qt 4.8 or higher and add to PATH
    pause
    exit /b 1
)

REM Get Qt version
for /f "tokens=2 delims= " %%i in ('qmake -version 2^>nul') do set QT_VERSION=%%i
if defined QT_VERSION (
    echo Detected Qt version: %QT_VERSION%
) else (
    echo Could not determine Qt version
)

REM Check for make (nmake or mingw32-make)
where nmake >nul 2>&1
if %ERRORLEVEL% equ 0 (
    set MAKE=nmake
) else (
    where mingw32-make >nul 2>&1
    if %ERRORLEVEL% equ 0 (
        set MAKE=mingw32-make
    ) else (
        echo Error: Neither nmake nor mingw32-make found!
        echo Please install Visual Studio or MinGW
        pause
        exit /b 1
    )
)

echo Using: %MAKE%

REM Clean previous build
echo Cleaning previous build...
cd "%BUILD_DIR%"
if exist Makefile (
    %MAKE% clean >nul 2>&1
)
cd ..

REM Copy project file to build directory
copy "%PROJECT_FILE%" "%BUILD_DIR%" >nul

REM Build the project
echo Building %PROJECT_NAME%...
cd "%BUILD_DIR%"

qmake "%PROJECT_FILE%" -spec win32-g++
if %ERRORLEVEL% neq 0 (
    echo Error: qmake failed!
    pause
    exit /b 1
)

echo Running %MAKE%...
%MAKE%
if %ERRORLEVEL% neq 0 (
    echo Error: %MAKE% failed!
    pause
    exit /b 1
)

REM Copy output files
echo Build successful!
echo Copying files to output directory...

REM Copy executable
if exist "release\%PROJECT_NAME%.exe" (
    copy "release\%PROJECT_NAME%.exe" "..\%OUTPUT_DIR%\" >nul
    echo Executable copied to: ..\%OUTPUT_DIR%\%PROJECT_NAME%.exe
)

REM Copy debug executable
if exist "debug\%PROJECT_NAME%.exe" (
    copy "debug\%PROJECT_NAME%.exe" "..\%OUTPUT_DIR%\%PROJECT_NAME%_debug.exe" >nul
    echo Debug executable copied to: ..\%OUTPUT_DIR%\%PROJECT_NAME%_debug.exe
)

REM Copy resources
cd ..
if exist "UI\images" (
    xcopy "UI\images" "%OUTPUT_DIR%\images" /E /I /Q >nul
)

if exist "Lib" (
    xcopy "Lib" "%OUTPUT_DIR%\Lib" /E /I /Q >nul
)

REM Show summary
echo.
echo ==========================================
echo Build Summary
echo ==========================================
echo Project: %PROJECT_NAME%
echo Qt Version: %QT_VERSION%
echo Build Directory: %BUILD_DIR%
echo Output Directory: %OUTPUT_DIR%
echo Executable: %OUTPUT_DIR%\%PROJECT_NAME%.exe
echo.

REM Check if executable exists
if exist "%OUTPUT_DIR%\%PROJECT_NAME%.exe" (
    echo Build completed successfully!
    echo To run: cd %OUTPUT_DIR% ^& start %PROJECT_NAME%.exe
) else (
    echo Warning: Executable not found in output directory
)

echo ==========================================
pause
