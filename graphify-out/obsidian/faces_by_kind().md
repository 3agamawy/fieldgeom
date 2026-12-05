---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# faces_by_kind()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:80](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:80)

```cpp
template <typename Count>
void faces_by_kind(JsonWriter& j, const Count* counts) {
  j.begin_object(true);
  for (int k = 0; k < brep::kSurfaceKindCount; ++k) {
    j.key(brep::to_string(static_cast<brep::SurfaceKind>(k))).count(counts[k]);
  }
  j.end_object();
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]
- [[write_summary()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer