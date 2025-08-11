@echo off

REM Set paths
set SOURCE_DIR=F:\CodingLibrary\XIVInputStandalone
set BUILD_DIR=%SOURCE_DIR%\out\build

REM Create build directory if it doesn't exist
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"
cd /d "%BUILD_DIR%"

REM Run CMake configuration
cmake "%SOURCE_DIR%" -G "Visual Studio 17 2022" -A x64

REM Build the project (change Debug to Release if needed)
cmake --build . --config Debug

pause