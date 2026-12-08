---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L519"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# feet_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:519](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:519)

```cpp
// A box around the foot points of a cell on a face. q: the foot of its centre. X: none is farther
// from q.
template <class R>
FG_HD void feet_of(const FaceT<R>& f, const Corners<R>& cell, const P<R>& q, R H, R X,
                   Corners<R>& o) {
  if (f.kind == kPlane) {
    for (int k = 0; k < 8; ++k) {
      o.at[k] = cell.at[k] - times(dot(cell.at[k] - f.o, f.z), f.z);
    }
    return;
  }
  if (f.kind == kCylinder && X < f.r) {
    const Axial<R> l = axial(f.o, f.z, q);
    if (l.rho > R(0)) {
      // Along the axis the feet are as far apart as the points. Around it a chord of length X
      // leaves the tangent plane by X^2 / 2r.
      const P<R> u = times(R(1) / l.rho, l.flat);
      o.start(q, times(H * R(1.00001), f.z), times(X, cross(f.z, u)),
              times(R(0.50001) * X * X / f.r, u));
      return;
    }
  }
  o.start(q, X);
}
```
<!-- context:end -->

## Connections
- [[dot-feet()]] - `calls` [INFERRED]
- [[Corners]] - `references` [EXTRACTED]
- [[FG_HD]] - `references` [EXTRACTED]
- [[FaceT]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[axial()]] - `calls` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[cross()_1]] - `calls` [EXTRACTED]
- [[dot()]] - `calls` [EXTRACTED]
- [[times()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11