---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 12"
location: "L531"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_12
---

# in_trim()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:531](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:531)

```cpp
Tri in_trim(const FaceSet::Data& d, const PFace& f, const IVec3& q) {
  if (!f.exact) {
    return Tri::Maybe;
  }
  if (f.trim.empty()) {
    return Tri::Yes;  // a whole sphere or a whole torus
  }
  if (q.x.lo() > f.box.hi.x || q.x.hi() < f.box.lo.x || q.y.lo() > f.box.hi.y ||
      q.y.hi() < f.box.lo.y || q.z.lo() > f.box.hi.z || q.z.hi() < f.box.lo.z) {
    return Tri::No;
  }
  switch (f.g.kind) {
    case SurfaceKind::Plane:
      return in_plane(d, f, q);
    case SurfaceKind::Cylinder:
    case SurfaceKind::Cone:
      return in_ruled(d, f, q);
    case SurfaceKind::Sphere:
      return in_sphere(d, f, q);
    default:
      return in_torus(d, f, q);
  }
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-run()_4]] - `calls` [INFERRED]
- [[dot-tip()]] - `calls` [INFERRED]
- [[Data_1]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[cusp_side()]] - `calls` [INFERRED]
- [[follow_ray()]] - `calls` [INFERRED]
- [[hit_face()]] - `calls` [INFERRED]
- [[in_plane()]] - `calls` [EXTRACTED]
- [[in_ruled()]] - `calls` [EXTRACTED]
- [[in_sphere()]] - `calls` [EXTRACTED]
- [[in_torus()]] - `calls` [EXTRACTED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_12