---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L394"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# Corners

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Corners` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:394](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:394)

```cpp
// The eight corners of a box about c, and how far each is at most from a few points of the solid.
// The header comment of bricks_build.cpp says why eight corners are enough.
template <class R>
struct Corners {
  P<R> at[8];
  R upper[Anchors<R>::kMost][8];
  int anchors;

  FG_HD void start(const P<R>& c, const P<R>& a, const P<R>& b, const P<R>& d) {
    for (int k = 0; k < 8; ++k) {
      const P<R> e = (k & 1) != 0 ? c + a : c - a;
      const P<R> f = (k & 2) != 0 ? e + b : e - b;
      at[k] = (k & 4) != 0 ? f + d : f - d;
    }
  }
  FG_HD void start(const P<R>& c, R half) {
    start(c, {half, R(0), R(0)}, {R(0), half, R(0)}, {R(0), R(0), half});
  }
  FG_HD void measure(const Anchors<R>& from) {
    anchors = from.count;
    for (int i = 0; i < anchors; ++i) {
      for (int k = 0; k < 8; ++k) {
        upper[i][k] = norm(at[k] - from.x[i]) + from.err[i];
      }
    }
  }
  FG_HD bool beats(const R (&lower)[8], R pad) const {
    for (int i = 0; i < anchors; ++i) {
      bool all = true;
      for (int k = 0; k < 8 && all; ++k) {
        all = lower[k] > upper[i][k] + pad;
      }
      if (all) {
        return true;
      }
    }
    return false;
  }
  // For everything within r of a convex set whose point nearest to c is x.
  FG_HD bool beats(const P<R>& c, const P<R>& x, R r, R pad) const {
    const P<R> way = c - x;
    const R len = norm(way);
    if (!(len > r + pad)) {
      return false;
    }
    R lower[8];
    for (int k = 0; k < 8; ++k) {
      lower[k] = dot(way, at[k] - x) / len - r;
    }
    return beats(lower, pad);
  }
  FG_HD bool beats_box(const P<R>& c, const P<R>& lo, const P<R>& hi, R pad) const {
    return beats(c, P<R>{held(c.x, lo.x, hi.x), held(c.y, lo.y, hi.y), held(c.z, lo.z, hi.z)}, R(0),
                 pad);
  }
  // For everything within r of the circle about o.
  FG_HD bool beats_ring(const P<R>& c, const P<R>& o, const P<R>& z, R big, R r, R pad) const {
    const Axial<R> l = axial(o, z, c);
    if (l.rho >= big) {
      return beats(c, o + times(big / l.rho, l.flat), r, pad);
    }
    const R len = length(big - l.rho, l.up);
    if (!(len > r + pad)) {
      return false;
    }
    R lower[8];
    for (int k = 0; k < 8; ++k) {
      const Axial<R> p = axial(o, z, at[k]);
      lower[k] = ((big - l.rho) * (big - p.rho) + l.up * p.up) / len - r;
    }
    return beats(lower, pad);
  }
  FG_HD bool beats(const P<R>& c, const FaceT<R>& f, const FootT<R>& q, R pad) const {
    if (f.kind == kPlane) {
      return beats(c, q.q, R(0), pad);
    }
    R lower[8];
    if (f.kind == kTorus) {
      const Axial<R> l = axial(f.o, f.z, c);
      if (length(l.rho - f.big, l.up) >= f.r) {
```
*… 44 more lines: [include/fieldgeom/brep/brick_parts.h:391-514](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:391)*
<!-- context:end -->

## Connections
- [[dot-beats()]] - `method` [EXTRACTED]
- [[dot-beats_box()]] - `method` [EXTRACTED]
- [[dot-beats_ring()]] - `method` [EXTRACTED]
- [[dot-corners()_2]] - `references` [EXTRACTED]
- [[dot-feet()]] - `references` [EXTRACTED]
- [[dot-measure()]] - `method` [EXTRACTED]
- [[dot-start()_1]] - `method` [EXTRACTED]
- [[dot-use_stays()]] - `references` [EXTRACTED]
- [[dot-vote_stays()]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[anchors_1]] - `defines` [EXTRACTED]
- [[at_1]] - `defines` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[feet_of()]] - `references` [EXTRACTED]
- [[upper]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11