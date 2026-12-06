---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L329"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# small()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:329](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:329)

```cpp
std::string small(double v) {
  char buffer[48];
  std::snprintf(buffer, sizeof buffer, "%.3g", v);
  return buffer;
}
```
<!-- context:end -->

## Connections
- [[report.cpp]] - `contains` [EXTRACTED]
- [[report_text()]] - `calls` [EXTRACTED]
- [[string_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer