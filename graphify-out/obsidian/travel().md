---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 119"
location: "L190"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_119
---

# travel()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:190](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:190)

```cpp
// The way the loop travels along an edge at one of the edge's two ends, as a unit vector.
Vec3 travel(const Stretch& st, bool at_end, bool along) {
  Vec3 t = st.frame.x;
  if (st.kind != CurveKind::Line) {
    const Dir2 d = at_end ? st.d1 : st.d0;
    const double len = std::hypot(d.c, d.s);
    t = (-st.a * d.s / len) * st.frame.x + (st.b * d.c / len) * st.frame.y;
    t = t / norm(t);
  }
  return along ? t : -t;
}
```
<!-- context:end -->

## Connections
- [[dot-corners()]] - `calls` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[norm()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_119