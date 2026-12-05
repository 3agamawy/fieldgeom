---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L360"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# curve_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:360](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:360)

```cpp
const char* curve_name(int k) { return brep::to_string(static_cast<brep::CurveKind>(k)); }
```
<!-- context:end -->

## Connections
- [[report.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer