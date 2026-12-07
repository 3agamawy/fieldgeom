---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 232"
location: "L422"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_232
---

# in_torus()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:422](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:422)

```cpp
// A face that is a rectangle in the torus's two angles needs no path. Any other face is asked
// along the two ways of face_set_data.h, to a point whose side was found when the solid was
// prepared: the side changes with every crossing on the way.
Tri in_torus(const FaceSet::Data& d, const PFace& f, const IVec3& q) {
  if (f.known.empty()) {
    const IVec3 l = to_frame(f.g.frame, q);
    const Interval rho = sqrt(sqr(l.x) + sqr(l.y));
    return both(on_stretch(f.around, l.x, l.y), on_stretch(f.tube, rho - Interval(f.g.big), l.z));
  }
  Tri to_ring[kRings] = {Tri::Maybe, Tri::Maybe, Tri::Maybe};
  bool asked[kRings] = {false, false, false};
  for (const KnownPoint& known : f.known) {
    const int ring = known.ring;
    if (!asked[ring]) {
      to_ring[ring] = torus_to_ring(d, f, q, ring);
      asked[ring] = true;
    }
    if (to_ring[ring] == Tri::Maybe) {
      continue;
    }
    const Tri along = torus_along_ring(d, f, q, IVec3(known.point), ring);
    if (along != Tri::Maybe) {
      // The same answer on both ways: an even number of crossings in all.
      return ((to_ring[ring] == along) == known.inside) ? Tri::Yes : Tri::No;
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
- [[both()_1]] - `calls` [INFERRED]
- [[in_trim()]] - `calls` [EXTRACTED]
- [[on_stretch()]] - `calls` [INFERRED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]
- [[to_frame()]] - `calls` [INFERRED]
- [[torus_along_ring()]] - `calls` [EXTRACTED]
- [[torus_to_ring()]] - `calls` [EXTRACTED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_232