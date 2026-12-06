---
source_file: "apps/fg/view.cpp"
type: "code"
community: "Community 71"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_71
---

# matrix()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view.cpp]] · [apps/fg/view.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.cpp:36)

```cpp
void matrix(JsonWriter& j, const Transform& t) {
  j.begin_array(true);
  for (const Vec3& v : {t.origin, t.x, t.y, t.z}) j.number(v.x).number(v.y).number(v.z);
  j.end_array();
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[Transform_1]] - `references` [EXTRACTED]
- [[view.cpp]] - `contains` [EXTRACTED]
- [[view_model_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_71