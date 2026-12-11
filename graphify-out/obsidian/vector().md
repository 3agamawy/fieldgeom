---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Community 130"
location: "L174"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_130
---

# vector()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:174](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:174)

```cpp
void vector(JsonWriter& w, const Vec3& v) {
  w.begin_array(true).exact(v.x).exact(v.y).exact(v.z).end_array();
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[sample_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_130