---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:64](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:64)

```cpp
void box(JsonWriter& j, const brep::Extent& e) {
  if (!e.valid) {
    j.null();
    return;
  }
  j.begin_object(true);
  j.key("min");
  vec(j, e.min);
  j.key("max");
  vec(j, e.max);
  j.key("size");
  vec(j, e.max - e.min);
  j.end_object();
}
```
<!-- context:end -->

## Connections
- [[Extent]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[vec()]] - `calls` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]
- [[write_summary()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer