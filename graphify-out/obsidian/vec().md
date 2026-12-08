---
source_file: "src/io/report.cpp"
type: "code"
community: "Community 50"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_50
---

# vec()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:60](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:60)

```cpp
void vec(JsonWriter& j, Vec3 v) {
  j.begin_array(true).number(v.x).number(v.y).number(v.z).end_array();
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[box()_2]] - `calls` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[write_assembly()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_50