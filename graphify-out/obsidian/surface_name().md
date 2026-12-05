---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L359"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# surface_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:359](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:359)

```cpp
const char* surface_name(int k) { return brep::to_string(static_cast<brep::SurfaceKind>(k)); }
```
<!-- context:end -->

## Connections
- [[report.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer