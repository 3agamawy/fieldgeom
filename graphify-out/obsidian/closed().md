---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# closed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:23](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:23)

```cpp
bool closed(const brep::SolidCheck& c) {
  return !c.shells.empty() &&
         std::all_of(c.shells.begin(), c.shells.end(), [](const auto& s) { return s.closed; });
}
```
<!-- context:end -->

## Connections
- [[SolidCheck]] - `references` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[report_text()]] - `calls` [EXTRACTED]
- [[totals_of()]] - `calls` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer