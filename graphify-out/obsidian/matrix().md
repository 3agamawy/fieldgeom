---
source_file: "apps/fg/view.cpp"
type: "code"
community: "Community 76"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_76
---

# matrix()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view.cpp]] · [apps/fg/view.cpp:37](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.cpp:37)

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
- [[Transform_2]] - `references` [EXTRACTED]
- [[view.cpp]] - `contains` [EXTRACTED]
- [[view_model_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_76