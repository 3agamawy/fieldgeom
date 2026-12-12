---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# grown()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:55](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:55)

```cpp
Box3 grown(const Box3& b, double by) {
  return {{b.lo.x - by, b.lo.y - by, b.lo.z - by}, {b.hi.x + by, b.hi.y + by, b.hi.z + by}};
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[dirty_boxes()]] - `calls` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246