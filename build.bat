@echo off
REM filepath: build.bat

setlocal enabledelayedexpansion

set PROJECT=stackle

if not exist "build" (
    echo Setting up build directory...
    cmake -S . -B build -DCMAKE_POLICY_VERSION_MINIMUM='3.5'
)

echo Building project %PROJECT%...
cmake --build build

set EXECUTABLE=.\build\stackle\stackle.exe

if exist "%EXECUTABLE%" (
    echo Running %PROJECT%...
    "%EXECUTABLE%"
) else (
    echo Error: Executable %EXECUTABLE% not found.
    exit /b 1
)