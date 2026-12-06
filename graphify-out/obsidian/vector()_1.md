---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Expected Shell Data"
location: "L162"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# vector()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:162](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:162)

```cpp
void vector(JsonWriter& w, const Vec3& v) {
  w.begin_array(true).number(v.x).number(v.y).number(v.z).end_array();
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[write_json()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data