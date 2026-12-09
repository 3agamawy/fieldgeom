---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 238"
location: "L98"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# put()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:98](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:98)

```cpp
void put(JsonWriter& w, const Vec3& v) {
  w.begin_array(true).exact(v.x).exact(v.y).exact(v.z).end_array();
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[map_pack()]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[view_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238