@echo off
cd /d "%~dp0"
where em++ >nul 2>nul || (echo ERROR: em++ was not found. Activate the Emscripten SDK first. & exit /b 1)
em++ wasm_bridge.cpp -std=c++17 -O2 -sWASM=1 -sMODULARIZE=1 -sEXPORT_NAME=createTelecomModule -sEXPORTED_FUNCTIONS=_runAlgorithms -sEXPORTED_RUNTIME_METHODS=cwrap -sALLOW_MEMORY_GROWTH=1 -o telecom.js
if errorlevel 1 exit /b 1
echo Build complete: telecom.js and telecom.wasm
