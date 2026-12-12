---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 306"
location: "L566"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_306
---

# put()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:566](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:566)

```cpp
void put(JsonWriter& w, const Vec3& p) {
  w.begin_array(true).number(p.x).number(p.y).number(p.z).end_array();
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[recognise.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_45]] - `references` [EXTRACTED]
- [[vector_68]] - `references` [EXTRACTED]
- [[write_members()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_306