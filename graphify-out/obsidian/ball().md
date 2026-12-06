---
source_file: "tests/prim_support.h"
type: "code"
community: "Product Readiness and Identity"
location: "L124"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# ball()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[prim_support.h]] · [tests/prim_support.h:124](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:124)

```cpp
// The part of a sphere around (0, 0, zc) between two angles measured from +z.
inline Patch ball(double r, double zc, double from, double to) {
  return {[=](double u, double v) {
            const double t = from + u * (to - from);
            return Vec3{r * std::sin(t) * std::cos(2 * kPi * v),
                        r * std::sin(t) * std::sin(2 * kPi * v), zc + r * std::cos(t)};
          },
          r * std::fabs(to - from), 2 * kPi * r};
}
```
<!-- context:end -->

## Connections
- [[Patch]] - `references` [EXTRACTED]
- [[patches()]] - `calls` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity