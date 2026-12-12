---
source_file: "src/query/curvature.cpp"
type: "code"
community: "Community 56"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# plane()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[querycurvature.cpp]] · [src/query/curvature.cpp:63](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp:63)

```cpp
brep::FaceSurface plane(const Vec3& origin, const Vec3& normal) {
  brep::FaceSurface s;
  s.found = true;
  s.g.kind = brep::SurfaceKind::Plane;
  Vec3 a;
  Vec3 b;
  basis(normal, a, b);
  s.g.frame = Frame3{origin, a, b, normal};  // x, y and the normal in the order of a right hand
  return s;
}
```
<!-- context:end -->

## Connections
- [[FaceSurface]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[basis()_3]] - `calls` [EXTRACTED]
- [[querycurvature.cpp]] - `contains` [EXTRACTED]
- [[surface_of()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56