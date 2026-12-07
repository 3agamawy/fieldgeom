---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 232"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_232
---

# on_path()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:42](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:42)

```cpp
// Is a point of the path's plane, and of the surface, on the path itself?
Tri on_path(const Path& p, const IVec3& x) {
  switch (p.kind) {
    case Path::Kind::Ray:
      return positive(dot(x - p.q, p.d));
    case Path::Kind::Ruling:
      // The plane cuts the surface along two straight lines. The path is on the nearer one.
      return both(positive(dot(x - p.o, p.u)), positive(dot(x - p.q, p.d)));
    case Path::Kind::Tube: {
      // The plane cuts the torus in two circles, one on each side of the axis.
      const IVec3 v = x - p.o;
      return both(positive(dot(v, p.s) + Interval(p.big)), on_arc(p, v));
    }
    case Path::Kind::Rim: {
      // The plane cuts the torus in two circles about the axis: one outside the tube's centre
      // circle and one inside it.
      const IVec3 v = x - p.o;
      const Interval beyond = sqr_norm(v) - sqr(Interval(p.big));
      return both(positive(p.outer ? beyond : -beyond), on_arc(p, v));
    }
    default:
      return on_arc(p, x - p.o);
  }
}
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Path]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[both()_1]] - `calls` [INFERRED]
- [[cross_edge()]] - `calls` [EXTRACTED]
- [[cross_pieces()]] - `calls` [EXTRACTED]
- [[dot()_3]] - `calls` [INFERRED]
- [[odd()]] - `calls` [EXTRACTED]
- [[on_arc()]] - `calls` [EXTRACTED]
- [[positive()]] - `calls` [INFERRED]
- [[settle()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqr_norm()]] - `calls` [INFERRED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_232