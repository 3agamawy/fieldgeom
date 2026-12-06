---
source_file: "include/fieldgeom/prim/kernels.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L76"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Generator_Geometry
---

# cone_value()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernels.h]] · [include/fieldgeom/prim/kernels.h:76](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/kernels.h:76)

```cpp
// In the half-plane (rho, z) the solid is the region between the axis, the two caps and the
// slanted side from A = (r1, -h) to B = (r2, +h). The distance to the surface is the distance to
// the nearest of those three segments; the sign comes from which side of them the point is on.
template <class S>
S cone_value(double r1, double r2, double h, const S& x, const S& y, const S& z) {
  const S zero(0.0);
  const S rho = sqrt(sqr(x) + sqr(y));
  const S run = S(r2) - S(r1);   // B - A, radial part
  const S rise = S(2.0) * S(h);  // B - A, axial part
  const S a = rho - S(r1);       // P - A
  const S b = z + S(h);
  const S t = min(max((a * run + b * rise) / (sqr(run) + sqr(rise)), zero), S(1.0));
  const S side = sqr(a - t * run) + sqr(b - t * rise);
  const S bottom = sqr(max(a, zero)) + sqr(b);
  const S top = sqr(max(rho - S(r2), zero)) + sqr(z - S(h));
  const S inside = max(abs(z) - S(h), a * rise - b * run);  // negative inside
  return with_sign_of(sqrt(min(side, min(bottom, top))), inside);
}
```
<!-- context:end -->

## Connections
- [[kernels.h]] - `contains` [EXTRACTED]
- [[range()]] - `calls` [INFERRED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]
- [[with_sign_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Fixture_Generator_Geometry