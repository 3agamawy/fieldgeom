---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L320"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# num()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:320](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:320)

```cpp
std::string num(double v) {
  char buffer[48];
  std::snprintf(buffer, sizeof buffer, "%.4f", v == 0.0 ? 0.0 : v);
  std::string s = buffer;
  while (s.back() == '0') s.pop_back();
  if (s.back() == '.') s.pop_back();
  return s == "-0" ? "0" : s;
}
```
<!-- context:end -->

## Connections
- [[box_text()]] - `calls` [EXTRACTED]
- [[point()]] - `calls` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[report_text()]] - `calls` [EXTRACTED]
- [[string_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer