from pathlib import Path
r=Path(__file__).parent
required=["index.html","styles.css","app.js","main.cpp","wasm_bridge.cpp","README.txt","run_gui.bat","build_wasm.bat"]
missing=[x for x in required if not (r/x).exists()]
assert not missing, f"Missing: {missing}"
h=(r/"index.html").read_text(encoding="utf-8")
j=(r/"app.js").read_text(encoding="utf-8")
for x in ["dashboard","topology","shortest","mst","flow","algorithms","tests"]: assert f'id="{x}"' in h
for x in ["function dijkstra","function prim","function kruskal","function maxFlow","function mergeSort","function quickSort"]: assert x in j
print("GUI smoke test: PASS")
