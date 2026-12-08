---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 211"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# box_lower()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:41](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:41)

```cpp
// A lower bound of the distance from p to anything in the box.
double box_lower(const Box3& b, const Vec3& p) {
  const double dx = std::max({b.lo.x - p.x, p.x - b.hi.x, 0.0});
  const double dy = std::max({b.lo.y - p.y, p.y - b.hi.y, 0.0});
  const double dz = std::max({b.lo.z - p.z, p.z - b.hi.z, 0.0});
  return std::sqrt(dx * dx + dy * dy + dz * dz) * (1.0 - 1e-14);
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[nearest_on()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211