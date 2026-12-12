---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 397"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_397
---

# plate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:49)

```cpp
// A plate of 60 x 40 x 6 with a hole of 10 through it, its axis at (x, 0).
Part plate(double x) {
  Graph g;
  const NodeId box = g.add(Kind::Box, {}, {60.0, 40.0, 6.0}, "plate");
  const NodeId tool = g.add(Kind::Cylinder, {}, {10.0, 20.0}, "hole");
  const NodeId placed = g.add(Kind::Transform, {tool}, {x, 0.0, 0.0});
  return made("plate, hole at " + std::to_string(x), g, g.add(Kind::Difference, {box, placed}, {}));
}
```
<!-- context:end -->

## Connections
- [[Part_7]] - `references` [EXTRACTED]
- [[TEST()_35]] - `calls` [EXTRACTED]
- [[made()_4]] - `calls` [EXTRACTED]
- [[view_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_397