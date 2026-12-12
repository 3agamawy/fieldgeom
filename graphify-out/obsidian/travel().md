---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 28"
location: "L422"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# travel()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:422](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:422)

```cpp
// The way the loop travels along an edge at one of the edge's two ends, as a unit vector. The
// zero vector when the edge's curve has no direction there.
Vec3 travel(const FaceSet::Data& d, const PEdge& e, bool at_end, bool along) {
  Vec3 t;
  if (e.pieces != kNoIndex) {
    t = travel_at(d.curves[e.pieces], at_end);
  } else {
    const Stretch& st = e.st;
    t = st.frame.x;
    if (st.kind != CurveKind::Line) {
      const Dir2 at = at_end ? st.d1 : st.d0;
      const double len = hypot2(at.c, at.s);
      t = (-st.a * at.s / len) * st.frame.x + (st.b * at.c / len) * st.frame.y;
      t = t / norm(t);
    }
  }
  return along ? t : -t;
}
```
<!-- context:end -->

## Connections
- [[dot-corners()_3]] - `calls` [EXTRACTED]
- [[Data_1]] - `references` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[travel_at()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28