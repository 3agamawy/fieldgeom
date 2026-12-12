---
source_file: "tests/solid_leaf_test.cpp"
type: "code"
community: "Community 156"
location: "L147"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_156
---

# place()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[solid_leaf_test.cpp]] · [tests/solid_leaf_test.cpp:147](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:147)

```cpp
NodeId place(Graph& g, NodeId n, const Frame3& f, double scale) {
  const NodeId moved = g.add(Kind::Transform, {n},
                             {f.origin.x, f.origin.y, f.origin.z, f.x.x, f.x.y, f.x.z, f.y.x, f.y.y,
                              f.y.z, f.z.x, f.z.y, f.z.z});
  return scale == 1.0 ? moved : g.add(Kind::Scale, {moved}, {scale});
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[TEST()_41]] - `calls` [EXTRACTED]
- [[TEST()_7]] - `calls` [INFERRED]
- [[solid_leaf_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_156