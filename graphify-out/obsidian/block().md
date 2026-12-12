---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 397"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_397
---

# block()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:58](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:58)

```cpp
// A block with a round pocket, a cone on top and a ball beside it.
Part block() {
  Graph g;
  const NodeId box = g.add(Kind::Box, {}, {40.0, 30.0, 20.0});
  const NodeId ball = g.add(Kind::Sphere, {}, {16.0});
  const NodeId pocket = g.add(Kind::Transform, {ball}, {8.0, 0.0, 10.0});
  const NodeId cut = g.add(Kind::Difference, {box, pocket}, {});
  const NodeId cone = g.add(Kind::Cone, {}, {12.0, 4.0, 10.0});
  const NodeId on_top = g.add(Kind::Transform, {cone}, {-10.0, 0.0, 15.0});
  const NodeId pin = g.add(Kind::Capsule, {}, {6.0, 14.0});
  const NodeId beside = g.add(Kind::Transform, {pin}, {0.0, 22.0, 0.0});
  return made("block", g, g.add(Kind::Union, {cut, on_top, beside}, {}));
}
```
<!-- context:end -->

## Connections
- [[Part_7]] - `references` [EXTRACTED]
- [[TEST()_40]] - `calls` [EXTRACTED]
- [[made()_4]] - `calls` [EXTRACTED]
- [[view_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_397