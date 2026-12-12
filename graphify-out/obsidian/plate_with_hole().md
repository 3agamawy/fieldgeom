---
source_file: "tests/edit_test.cpp"
type: "code"
community: "Community 322"
location: "L87"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# plate_with_hole()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit_test.cpp]] · [tests/edit_test.cpp:87](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:87)

```cpp
double plate_with_hole(const Vec3& p, double cx, double cy, double r) {
  const double rho = fg::hypot2(p.x - cx, p.y - cy);
  const double side = std::min({p.x, kLength - p.x, p.y, kWidth - p.y});  // > 0 inside the outline
  if (p.z > kThick || p.z < 0.0) {
    const double up = p.z > kThick ? p.z - kThick : -p.z;
    return rho >= r ? up : fg::hypot2(r - rho, up);
  }
  const double depth = std::min({p.z, kThick - p.z, side});
  if (!(r > 0.0)) return -depth;     // no hole
  if (rho < r) return r - rho;       // in the hole: the wall is the nearest
  return -std::min(depth, rho - r);  // in the material
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[edit_test.cpp]] - `contains` [EXTRACTED]
- [[hold()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322