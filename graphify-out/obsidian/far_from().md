---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L479"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# far_from()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:479](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:479)

```cpp
double far_from(const Vec3& p, const Box3& b) {
  const Vec3 off{std::max({b.lo.x - p.x, 0.0, p.x - b.hi.x}),
                 std::max({b.lo.y - p.y, 0.0, p.y - b.hi.y}),
                 std::max({b.lo.z - p.z, 0.0, p.z - b.hi.z})};
  return norm(off);
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[refill()_1]] - `calls` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246