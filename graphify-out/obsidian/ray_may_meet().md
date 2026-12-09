---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Community 322"
location: "L739"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# ray_may_meet()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:739](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:739)

```cpp
bool ray_may_meet(const Box3& b, const Vec3& p, const Vec3& d, double pad) {
  double t0 = 0.0;
  double t1 = kInf;
  const double lo[3] = {b.lo.x - pad - p.x, b.lo.y - pad - p.y, b.lo.z - pad - p.z};
  const double hi[3] = {b.hi.x + pad - p.x, b.hi.y + pad - p.y, b.hi.z + pad - p.z};
  const double w[3] = {d.x, d.y, d.z};
  for (int i = 0; i < 3; ++i) {
    if (std::fabs(w[i]) < 1e-12) {
      if (lo[i] > 0.0 || hi[i] < 0.0) {
        return false;
      }
      continue;
    }
    const double a = lo[i] / w[i];
    const double c = hi[i] / w[i];
    t0 = std::max(t0, std::min(a, c));
    t1 = std::min(t1, std::max(a, c));
  }
  return t0 <= t1 + pad;
}
```
<!-- context:end -->

## Connections
- [[dot-run()_13]] - `calls` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[follow_ray()]] - `calls` [INFERRED]
- [[kernel.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322