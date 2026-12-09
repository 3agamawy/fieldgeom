---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 290"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_290
---

# put()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:80](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:80)

```cpp
void put(JsonWriter& w, const Vec3& v) {
  w.begin_array(true).exact(v.x).exact(v.y).exact(v.z).end_array();
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[axis_json()]] - `calls` [EXTRACTED]
- [[face.cpp]] - `contains` [EXTRACTED]
- [[surface_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_290