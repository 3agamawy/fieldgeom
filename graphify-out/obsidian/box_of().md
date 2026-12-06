---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L294"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# box_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:294](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:294)

```cpp
Box3 box_of(const Stretch& st) {
  if (st.kind == CurveKind::Line) {
    return hull(start_of(st), end_of(st)).box();
  }
  // The box of the whole curve: simple, and a stretch is seldom much smaller.
  const Frame3& f = st.frame;
  const Vec3 e{extent(st.a, st.b, f.x.x, f.y.x), extent(st.a, st.b, f.x.y, f.y.y),
               extent(st.a, st.b, f.x.z, f.y.z)};
  return (IVec3(f.origin) + IVec3(Interval(-e.x, e.x), Interval(-e.y, e.y), Interval(-e.z, e.z)))
      .box();
}
```
<!-- context:end -->

## Connections
- [[dot-everything()]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[edge_box()]] - `calls` [INFERRED]
- [[end_of()]] - `calls` [EXTRACTED]
- [[extent()]] - `calls` [EXTRACTED]
- [[face_box()]] - `calls` [INFERRED]
- [[hull()_1]] - `calls` [INFERRED]
- [[inflate()]] - `calls` [INFERRED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[point_at()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]
- [[start_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity