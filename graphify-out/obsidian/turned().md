---
source_file: "tests/prim_support.h"
type: "code"
community: "Product Readiness and Identity"
location: "L116"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# turned()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[prim_support.h]] · [tests/prim_support.h:116](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:116)

```cpp
// The segment from (r0, z0) to (r1, z1) in the half-plane (rho, z), turned around the z axis.
inline Patch turned(double r0, double z0, double r1, double z1) {
  return {[=](double u, double v) {
            const double r = r0 + u * (r1 - r0);
            return Vec3{r * std::cos(2 * kPi * v), r * std::sin(2 * kPi * v), z0 + u * (z1 - z0)};
          },
          std::hypot(r1 - r0, z1 - z0), 2 * kPi * std::max(r0, r1)};
}
```
<!-- context:end -->

## Connections
- [[Patch]] - `references` [EXTRACTED]
- [[patches()]] - `calls` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity