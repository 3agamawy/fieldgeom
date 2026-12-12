---
source_file: "tests/dfm_test.cpp"
type: "code"
community: "Community 332"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_332
---

# box_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm_test.cpp]] · [tests/dfm_test.cpp:58](vscode://file/C:/Users/3agamawy/fieldgeom/tests/dfm_test.cpp:58)

```cpp
Part box_at(double x, double y, double z, const Vec3& at) {
  Graph g;
  const NodeId box = g.add(Kind::Box, {}, {x, y, z});
  return made(g, g.add(Kind::Transform, {box}, {at.x, at.y, at.z}));
}
```
<!-- context:end -->

## Connections
- [[Part_4]] - `references` [EXTRACTED]
- [[TEST()_30]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dfm_test.cpp]] - `contains` [EXTRACTED]
- [[made()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_332