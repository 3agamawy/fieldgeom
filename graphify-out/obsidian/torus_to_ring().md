---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 232"
location: "L470"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_232
---

# torus_to_ring()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:470](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:470)

```cpp
Tri torus_to_ring(const FaceSet::Data& d, const PFace& f, const IVec3& q, int ring) {
  const Frame3& frame = f.g.frame;
  const IVec3 z(frame.z);
  const IVec3 l = to_frame(frame, q);
  Path path;
  path.kind = Path::Kind::Tube;
  path.big = f.g.big;
  if (!direction(l.x * IVec3(frame.x) + l.y * IVec3(frame.y), path.s)) {
    return Tri::Maybe;
  }
  path.o = IVec3(frame.origin) + Interval(f.g.big) * path.s;  // the centre of the tube here
  path.a = path.o;
  path.m = cross(path.s, z);  // the turn about the tube grows about this
  const IVec3 from = q - path.o;
  const IVec3 to = Interval(kTurn[ring][0]) * path.s + Interval(kTurn[ring][1]) * z;
  const Interval turn = dot(path.m, cross(from, to));
  if (turn.lo() > 0.0) {
    path.d = from;
    path.u = to;
  } else if (turn.hi() < 0.0) {
    path.d = to;
    path.u = from;
  } else {
    return Tri::Maybe;  // on the ring itself, or opposite it: another ring will do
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
- [[to_frame()]] - `calls` [INFERRED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_232