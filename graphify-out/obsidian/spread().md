---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L253"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# spread()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:253](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:253)

```cpp
// How far the foot points of a ball of radius H about c may lie from the foot of c. `round`: they
// may go all the way round the axis, and then this holds for any point that is one of them.
template <class R>
FG_HD R spread(const FaceT<R>& f, const P<R>& c, R H, bool& round) {
  round = false;
  if (f.kind == kPlane) {
    return H;
  }
  const bool ball = f.kind == kSphere;
  const Axial<R> a = axial(f.o, f.z, c);
  const R rho = ball ? norm(c - f.o) : a.rho;
  const R low = rho - H - R(2) * f.err;
  const R along = rho * f.s1 + a.up * f.c1 + f.tip;
  // Anywhere round the axis, and no farther along it than the points themselves.
  const R any = H + (f.kind == kCone    ? R(2) * most(along + H, R(0)) * f.s1
                     : f.kind == kTorus ? R(2) * (f.big + f.r)
                                        : R(2) * f.r);
  if (!(low > R(1e-6) * (R(1) + f.r + f.big))) {
    round = true;
    return any;
  }
  R o;
  if (f.kind == kCone) {
    const R off = away((rho - f.r) * f.c1 - a.up * f.s1);
    o = H * (R(1) + (rho + off + R(2) * H) / low);
  } else if (f.kind == kTorus) {
    const R t = length(rho - f.big, a.up) - H - R(2) * f.err;
    if (!(t > R(1e-6) * f.r)) {
      round = true;
      return any;
    }
    o = H * (f.r / t + (f.big + f.r) / low);
  } else {
    o = H * most(R(1), f.r / low);
  }
  return least(o * R(1.00001), any);
}
```
<!-- context:end -->

## Connections
- [[FG_HD]] - `references` [EXTRACTED]
- [[FaceT]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[away()]] - `calls` [EXTRACTED]
- [[axial()]] - `calls` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[face()]] - `calls` [EXTRACTED]
- [[grow()_3]] - `calls` [INFERRED]
- [[least()]] - `calls` [EXTRACTED]
- [[length()]] - `calls` [EXTRACTED]
- [[most()]] - `calls` [EXTRACTED]
- [[norm()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11