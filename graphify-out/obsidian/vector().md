---
source_file: "apps/fg/view_slices.cpp"
type: "code"
community: "Community 145"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# vector()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_slices.cpp]] · [apps/fg/view_slices.cpp:55](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_slices.cpp:55)

```cpp
void vector(JsonWriter& j, const Vec3& v) {
  j.begin_array(true).number(v.x).number(v.y).number(v.z).end_array();
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[view_slices.cpp]] - `contains` [EXTRACTED]
- [[view_slices_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145