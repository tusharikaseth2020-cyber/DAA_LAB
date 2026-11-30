TELECOMMUNICATION NETWORK EXPANSION OPTIMIZER - GUI PROJECT

WHAT WORKS IMMEDIATELY
- Dashboard, editable topology, Dijkstra, Prim, Kruskal, maximum flow, sorting/searching, and validation tests run fully offline in the browser.
- No npm install and no web framework are required.
- The GUI does NOT require WebAssembly to work.

QUICK START (RECOMMENDED)
Windows:
  Double-click run_gui.bat

Linux/macOS:
  python3 -m http.server 8000

Then open:
  http://localhost:8000

You can also open index.html directly for the local GUI engine. A localhost server is recommended if you want the optional WebAssembly integration.

OPTIONAL C++ / WEBASSEMBLY INTEGRATION
The supplied main.cpp is retained. wasm_bridge.cpp exposes runAlgorithms() to the browser.

Requirements:
- Emscripten SDK installed and activated so `em++` is available.

Build on Windows after activating Emscripten:
  build_wasm.bat

Equivalent command:
  em++ wasm_bridge.cpp -std=c++17 -O2 -sWASM=1 -sMODULARIZE=1 -sEXPORT_NAME=createTelecomModule -sEXPORTED_FUNCTIONS=_runAlgorithms -sEXPORTED_RUNTIME_METHODS=cwrap -sALLOW_MEMORY_GROWTH=1 -o telecom.js

After a successful build, telecom.js and telecom.wasm appear in this folder. Reload http://localhost:8000 and the GUI will show C++ READY in Algorithm Lab.

IMPORTANT DATA NOTE
All included telecom tower, distance, construction-cost, and capacity values are illustrative academic sample data. The interface does not claim they are verified field measurements.

FILES
- index.html: GUI structure
- styles.css: responsive styling
- app.js: offline GUI logic and visual algorithms
- main.cpp: original supplied C++ project source
- wasm_bridge.cpp: optional C++ WebAssembly bridge
- run_gui.bat: starts a local Python server on Windows
- build_wasm.bat: builds the optional C++ WebAssembly engine after Emscripten is activated
- smoke_test.py: checks required project files and key HTML/JS hooks
