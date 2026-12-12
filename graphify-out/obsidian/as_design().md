---
source_file: "tests/edit_test.cpp"
type: "code"
community: "Community 173"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# as_design()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit_test.cpp]] · [tests/edit_test.cpp:101](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:101)

```cpp
// The same part written as a design: a box, and a cylinder taken out of it.
std::shared_ptr<const fg::compile::Program> as_design(double cx, double cy, double r) {
  using fg::graph::Kind;
  fg::graph::Graph g;
  const fg::graph::NodeId box = g.add(Kind::Box, {}, {kLength, kWidth, kThick});
  fg::graph::NodeId root =
      g.add(Kind::Transform, {box}, {0.5 * kLength, 0.5 * kWidth, 0.5 * kThick});
  if (r > 0.0) {
    const fg::graph::NodeId drill = g.add(Kind::Cylinder, {}, {2.0 * r, kThick + 4.0});
    const fg::graph::NodeId placed = g.add(Kind::Transform, {drill}, {cx, cy, 0.5 * kThick});
    root = g.add(Kind::Difference, {root, placed}, {});
  }
  return fg::compile::compile(g, root).program;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [INFERRED]
- [[Program]] - `references` [EXTRACTED]
- [[edit_test.cpp]] - `contains` [EXTRACTED]
- [[hold()]] - `calls` [EXTRACTED]
- [[shared_ptr_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173