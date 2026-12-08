---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 258"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_258
---

# holds()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:39)

```cpp
bool holds(const Box3& b, const Vec3& p) {
  return p.x >= b.lo.x && p.x <= b.hi.x && p.y >= b.lo.y && p.y <= b.hi.y && p.z >= b.lo.z &&
         p.z <= b.hi.z;
}
```
<!-- context:end -->

## Connections
- [[dot-in_piece()]] - `calls` [EXTRACTED]
- [[dot-matters()]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[table.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_258