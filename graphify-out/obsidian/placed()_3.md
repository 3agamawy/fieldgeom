---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 279"
location: "L90"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# placed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:90](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:90)

```cpp
NodeId placed(Graph& g, NodeId n, const Frame3& f) {
  return g.add(Kind::Transform, {n},
               {f.origin.x, f.origin.y, f.origin.z, f.x.x, f.x.y, f.x.z, f.y.x, f.y.y, f.y.z, f.z.x,
                f.z.y, f.z.z});
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[TEST()_21]] - `calls` [EXTRACTED]
- [[design()_1]] - `calls` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279