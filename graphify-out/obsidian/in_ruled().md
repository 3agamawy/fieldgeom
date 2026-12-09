---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 12"
location: "L357"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_12
---

# in_ruled()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:357](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:357)

```cpp
// The straight line of a cylinder or a cone through the point. The face is bounded and the line
// is not, so far along it the line is outside the face. On a cone it runs away from the apex.
Tri in_ruled(const FaceSet::Data& d, const PFace& f, const IVec3& q) {
  const Frame3& frame = f.g.frame;
  const bool cone = f.g.kind == SurfaceKind::Cone;
  const IVec3 l = to_frame(frame, q);
  const IVec3 z(frame.z);
  Path path;
  path.kind = Path::Kind::Ruling;
  path.q = q;
  path.o = IVec3(frame.origin);
  path.a = path.o;
  // Near the apex the side is known from when the face was prepared, if the boundary keeps clear.
  if (cone && f.apex != Tri::Maybe) {
    const Interval up = l.z + Interval(f.g.r) / Interval(f.g.k);
    if (sqrt(sqr(l.x) + sqr(l.y) + sqr(up)).hi() < f.apex_clear) {
      return f.apex;
    }
  }
  if (direction(l.x * IVec3(frame.x) + l.y * IVec3(frame.y), path.u)) {
    path.m = cross(z, path.u);
    for (const double way : {1.0, -1.0}) {
      path.d = Interval(way) * z;
      const Tri r = odd(d, f, path);
      if (r != Tri::Maybe || cone) {
        return r;
      }
    }
    return Tri::Maybe;
  }
  if (!cone) {
    return Tri::Maybe;
  }
  // The apex: every straight line of the cone starts here, and any of them will do.
  for (const auto& t : kTurn) {
    path.u = Interval(t[0]) * IVec3(frame.x) + Interval(t[1]) * IVec3(frame.y);
    path.m = cross(z, path.u);
    path.d = z;
    const Tri r = odd(d, f, path);
    if (r != Tri::Maybe) {
      return r;
    }
  }
  return Tri::Maybe;
}
```
<!-- context:end -->

## Connections
- [[Data_1]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[in_trim()]] - `calls` [EXTRACTED]
- [[odd()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]
- [[to_frame()]] - `calls` [INFERRED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_12