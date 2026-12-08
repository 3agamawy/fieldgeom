---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L296"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# near_to()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:296](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:296)

```cpp
template <class R>
FG_HD NearT<R> near_to(const CurveT<R>& k, const P<R>& n, const P<R>& p) {
  NearT<R> o;
  o.on = true;
  o.w = R(0);
  if (k.kind == kLine) {
    R s = dot(p - k.o, k.z);
    if (s < R(0)) {
      s = R(0);
      o.on = (k.flags & kPastStart) != 0U;
    } else if (s > k.len) {
      s = k.len;
      o.on = (k.flags & kPastEnd) != 0U;
    }
    o.x = k.o + times(s, k.z);
    const P<R> y = p - o.x;
    o.dist = norm(y);
    o.w = dot(y, n);
  } else if (k.kind == kCircle) {
    const std::uint32_t arc = k.flags & kArcMask;
    const P<R> y0 = p - k.v0;
    const P<R> y1 = p - k.v1;
    const bool a = dot(y0, k.n0) >= R(0);
    const bool b = dot(y1, k.n1) >= R(0);
    if (arc == 0U || (arc == kArcMinor ? a && b : (arc == kArcHalf ? a : a || b))) {
      const Axial<R> l = axial(k.o, k.z, p);
      const P<R> u = l.rho > R(0) ? times(R(1) / l.rho, l.flat) : across(k.z);
      o.x = k.o + times(k.radius, u);
      o.dist = length(l.rho - k.radius, l.up);
      o.w = n.x * (l.rho - k.radius) + n.y * l.up;
    } else {
      const bool first = dot(y0, y0) <= dot(y1, y1);
      o.on = (k.flags & (first ? kPastStart : kPastEnd)) != 0U;
      const P<R> y = first ? y0 : y1;
      o.x = first ? k.v0 : k.v1;
      o.dist = norm(y);
      o.w = n.x * (dot(y, o.x - k.o) / k.radius) + n.y * dot(y, k.z);
    }
  } else if (k.kind == kPoint) {
    o.x = k.o;
    const P<R> y = p - k.o;
    o.dist = norm(y);
    o.w = dot(y, n);
  } else {
    o.x = {held(p.x, k.lo.x, k.hi.x), held(p.y, k.lo.y, k.hi.y), held(p.z, k.lo.z, k.hi.z)};
    o.dist = norm(p - o.x);
  }
  if ((k.flags & kLoose) != 0U) {
    const R by = R(kLooseBy) * o.dist;
    o.w = o.w > by ? o.w - by : (o.w < -by ? o.w + by : R(0));
  }
  return o;
}
```
<!-- context:end -->

## Connections
- [[dot-is_open()]] - `calls` [INFERRED]
- [[dot-operator()()_6]] - `calls` [INFERRED]
- [[dot-use_stays()]] - `calls` [INFERRED]
- [[dot-vote_stays()]] - `calls` [INFERRED]
- [[CurveT]] - `references` [EXTRACTED]
- [[FG_HD]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[across()]] - `calls` [EXTRACTED]
- [[axial()]] - `calls` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[dot()_1]] - `calls` [EXTRACTED]
- [[grow()_3]] - `calls` [INFERRED]
- [[held()]] - `calls` [EXTRACTED]
- [[length()]] - `calls` [EXTRACTED]
- [[norm()_1]] - `calls` [EXTRACTED]
- [[times()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11