@echo off
setlocal

if exist "build\Release\village_simulation.exe" (
    echo [System] Launching Village Life Simulation...
    "build\Release\village_simulation.exe"
) else if exist "build\village_simulation.exe" (
    echo [System] Launching Village Life Simulation...
    "build\village_simulation.exe"
) else if exist "village_simulation.exe" (
    echo [System] Launching Village Life Simulation...
    "village_simulation.exe"
) else (
    echo [ERROR] Executable not found. Please run build.bat first!
)
