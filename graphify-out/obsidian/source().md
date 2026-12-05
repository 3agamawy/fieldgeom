---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# source()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:97](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:97)

```cpp
void source(JsonWriter& j, const SourceRef& s) {
  j.key("id").count(s.entity_id);
  j.key("type").text(s.entity_type);
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[write_assembly()]] - `calls` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer