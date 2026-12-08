---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 239"
location: "L364"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_239
---

# middle_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:364](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:364)

```cpp
// A point of an edge away from its ends: the middle of an arc of a circle, or of the middle
// piece of a curve.
Vec3 middle_of(const FaceSet::Data& d, const PEdge& e) {
  if (e.pieces != kNoIndex) {
    const PieceCurve& curve = d.curves[e.pieces];
    const auto piece = static_cast<std::uint32_t>(curve.pieces.size() / 2);
    return point_at(curve, piece, Interval(0.5)).mid();
  }
  // Up to a third of a turn: half-way between the two ends. More: a quarter turn on from the
  // start, which every such stretch holds.
  const Stretch& st = e.st;
  double c = st.d0.c + st.d1.c;
  double s = st.d0.s + st.d1.s;
  if (st.sweep != Sweep::Minor || c * c + s * s < 1.0) {
    c = -st.d0.s;
    s = st.d0.c;
  }
  return point_at(st, Interval(c), Interval(s)).mid();
}
```
<!-- context:end -->

## Connections
- [[Data]] - `references` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[point_at()_1]] - `calls` [INFERRED]
- [[prepare_torus_rings()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_239