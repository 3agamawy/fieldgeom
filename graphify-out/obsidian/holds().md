---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 185"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# holds()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:27](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:27)

```cpp
bool holds(const Box3& b, const Vec3& p) {
  return p.x >= b.lo.x && p.x <= b.hi.x && p.y >= b.lo.y && p.y <= b.hi.y && p.z >= b.lo.z &&
         p.z <= b.hi.z;
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[add_round()]] - `calls` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[follow()_1]] - `calls` [EXTRACTED]
- [[followed()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185