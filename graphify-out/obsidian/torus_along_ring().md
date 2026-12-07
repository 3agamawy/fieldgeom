---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 232"
location: "L498"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_232
---

# torus_along_ring()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:498](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:498)

```cpp
Tri torus_along_ring(const FaceSet::Data& d, const PFace& f, const IVec3& a, const IVec3& b,
                     int ring) {
  const Frame3& frame = f.g.frame;
  const IVec3 x(frame.x);
  const IVec3 y(frame.y);
  const IVec3 z(frame.z);
  const IVec3 la = to_frame(frame, a);
  const IVec3 lb = to_frame(frame, b);
  Path path;
  path.kind = Path::Kind::Rim;
  path.big = f.g.big;
  path.outer = kTurn[ring][0] > 0.0;
  if (!direction(la.x * x + la.y * y, path.d) || !direction(lb.x * x + lb.y * y, path.u)) {
    return Tri::Maybe;
  }
  path.o = IVec3(frame.origin) + (Interval(f.g.r) * Interval(kTurn[ring][1])) * z;
  path.a = path.o;
  // Neither close together nor opposite each other: there the shorter way has no certain side.
  const IVec3 n = cross(path.d, path.u);
  if (!(sqr_norm(n).lo() >= 0.02)) {
    return Tri::Maybe;
  }
  const Interval turn = dot(z, n);
  if (turn.lo() > 0.0) {
    path.m = z;
  } else if (turn.hi() < 0.0) {
    path.m = Interval(-1.0) * z;
  } else {
    return Tri::Maybe;
  }
  return odd(d, f, path);
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Data_1]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[direction()]] - `calls` [INFERRED]
- [[dot()_3]] - `calls` [INFERRED]
- [[in_torus()]] - `calls` [EXTRACTED]
- [[odd()]] - `calls` [EXTRACTED]
- [[prepare_torus_rings()]] - `calls` [INFERRED]
- [[sqr_norm()]] - `calls` [INFERRED]
- [[to_frame()]] - `calls` [INFERRED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_232