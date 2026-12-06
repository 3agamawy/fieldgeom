---
source_file: "tests/prim_support.h"
type: "code"
community: "Product Readiness and Identity"
location: "L83"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# inside()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[prim_support.h]] · [tests/prim_support.h:83](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:83)

```cpp
// Is p strictly inside, by the definition of the shape? Written without the kernels.
inline bool inside(const Case& c, Vec3 p) {
  const Params& k = c.k;
  const double rho = std::hypot(p.x, p.y);
  switch (c.shape) {
    case Shape::Plane:
      return k[0] * p.x + k[1] * p.y + k[2] * p.z < k[3];
    case Shape::Sphere:
      return fg::norm(p) < k[0];
    case Shape::Box:
      return std::fabs(p.x) < k[0] && std::fabs(p.y) < k[1] && std::fabs(p.z) < k[2];
    case Shape::Cylinder:
      return rho < k[0] && std::fabs(p.z) < k[1];
    case Shape::Capsule:
      return std::hypot(rho, p.z - std::clamp(p.z, -k[1], k[1])) < k[0];
    case Shape::Cone:
      return std::fabs(p.z) < k[2] && rho < k[0] + (p.z + k[2]) * (k[1] - k[0]) / (2.0 * k[2]);
    case Shape::Torus:
      return std::hypot(rho - k[0], p.z) < k[1];
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[Case]] - `references` [EXTRACTED]
- [[TEST()_4]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity