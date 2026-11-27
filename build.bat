@echo off
setlocal enabledelayedexpansion

echo ==========================================================
echo  Building Village Life Simulation (Phase 2)
echo ==========================================================

:: Find CMake
set "CMAKE_BIN=cmake"
where cmake >nul 2>&1
if %ERRORLEVEL% neq 0 (
    if exist "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe" (
        set "CMAKE_BIN=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
    )
)

echo [CMake] Using: %CMAKE_BIN%
if not exist "build" mkdir build

echo [Configuring] Configuring project with CMake...
"%CMAKE_BIN%" -B build -A x64

if %ERRORLEVEL% neq 0 (
    echo [ERROR] CMake configuration failed.
    exit /b %ERRORLEVEL%
)

echo [Compiling] Building target (Release mode)...
"%CMAKE_BIN%" --build build --config Release

if %ERRORLEVEL% equ 0 (
    echo ==========================================================
    echo [SUCCESS] Build finished successfully!
    echo Executable location: build\Release\village_simulation.exe
    echo Run using: run.bat or .\build\Release\village_simulation.exe
    echo ==========================================================
) else (
    echo [ERROR] Build failed. Please inspect the log above.
    exit /b %ERRORLEVEL%
)
