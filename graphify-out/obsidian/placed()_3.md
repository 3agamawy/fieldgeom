---
source_file: "tests/shape_fingerprint_test.cpp"
type: "code"
community: "Community 254"
location: "L91"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_254
---

# placed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_fingerprint_test.cpp]] · [tests/shape_fingerprint_test.cpp:91](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:91)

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
- [[TEST()_22]] - `calls` [EXTRACTED]
- [[shape_fingerprint_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_254