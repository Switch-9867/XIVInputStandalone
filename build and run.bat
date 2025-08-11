@echo off

REM === Call your existing build script ===
call build.bat
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] Build script failed. Exiting...
    pause
    exit /b %ERRORLEVEL%
)

REM === Configuration ===
set CONFIG=Debug
set TARGET_NAME=XInputStandalone
set EXE_PATH=F:\CodingLibrary\XIVInputStandalone\out\build\%CONFIG%\%TARGET_NAME%.exe

REM === Run the built executable ===
if exist "%EXE_PATH%" (
    echo [INFO] Running %TARGET_NAME%.exe...
    start "" "%EXE_PATH%"
) else (
    echo [ERROR] Executable not found: %EXE_PATH%
)

pause