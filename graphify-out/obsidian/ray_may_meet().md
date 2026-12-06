---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L140"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# ray_may_meet()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:140](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:140)

```cpp
// Can the ray from p meet the box, grown by `pad`?
bool ray_may_meet(const Box3& b, const Vec3& p, const Vec3& way, double pad) {
  double t0 = 0.0;
  double t1 = kInf;
  const double lo[3] = {b.lo.x - pad - p.x, b.lo.y - pad - p.y, b.lo.z - pad - p.z};
  const double hi[3] = {b.hi.x + pad - p.x, b.hi.y + pad - p.y, b.hi.z + pad - p.z};
  const double w[3] = {way.x, way.y, way.z};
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
- [[Box3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[by_rays()]] - `calls` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity