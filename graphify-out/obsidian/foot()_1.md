---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L194"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# foot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:194](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:194)

```cpp
template <class R>
FG_HD FootT<R> foot(const FaceT<R>& f, const P<R>& p) {
  FootT<R> o;
  o.ok = true;
  o.rho = R(0);
  o.stretch = R(0);
  if (f.kind == kPlane) {
    const R up = dot(p - f.o, f.z);
    o.q = p - times(up, f.z);
    o.dist = away(up);
    return o;
  }
  Axial<R> a;
  if (f.kind == kSphere) {
    a.up = R(0);
    a.flat = p - f.o;
    a.rho = norm(a.flat);
  } else {
    a = axial(f.o, f.z, p);
  }
  o.rho = a.rho;
  if (!(a.rho > R(0))) {
    o.ok = false;
    a.flat = across(f.z);
  }
  const P<R> u = o.ok ? times(R(1) / a.rho, a.flat) : a.flat;
  const R by = o.ok ? R(1) / a.rho : R(kHuge);
  if (f.kind == kCone) {
    const R off = (a.rho - f.r) * f.c1 - a.up * f.s1;
    const R along = a.rho * f.s1 + a.up * f.c1 + f.tip;
    o.stretch = R(1) + away(off) * by;
    if (!(along > R(0))) {  // the tip is the nearest point. It has an entry of its own
      o.ok = false;
      o.dist = length(off, along);
      o.q = f.o - times(f.tip / f.c1, f.z);
      return o;
    }
    o.dist = away(off);
    o.q = p - times(off, times(f.c1, u) - times(f.s1, f.z));
    return o;
  }
  if (f.kind == kTorus) {
    const R m = a.rho - f.big;
    const R t = length(m, a.up);
    o.ok = o.ok && t > R(0);
    const P<R> n = t > R(0) ? times(m / t, u) + times(a.up / t, f.z) : u;
    o.dist = away(t - f.r);
    o.q = p - times(t - f.r, n);
    o.stretch = (f.big + f.r) * by + (t > R(0) ? f.r / t : R(kHuge));
    return o;
  }
  o.dist = away(a.rho - f.r);
  o.q = p - times(a.rho - f.r, u);
  o.stretch = f.r * by;
  return o;
}
```
<!-- context:end -->

## Connections
- [[dot-operator()()_6]] - `calls` [INFERRED]
- [[FG_HD]] - `references` [EXTRACTED]
- [[FaceT]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[across()]] - `calls` [EXTRACTED]
- [[away()]] - `calls` [EXTRACTED]
- [[axial()]] - `calls` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[dot()]] - `calls` [EXTRACTED]
- [[face()]] - `calls` [EXTRACTED]
- [[grow()_3]] - `calls` [INFERRED]
- [[length()]] - `calls` [EXTRACTED]
- [[norm()]] - `calls` [EXTRACTED]
- [[times()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11