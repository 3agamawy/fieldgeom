---
source_file: "src/query/curvature.cpp"
type: "code"
community: "Community 56"
location: "L191"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# foot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[querycurvature.cpp]] · [src/query/curvature.cpp:191](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp:191)

```cpp
FaceFoot foot(const compile::Program& program, const FaceGeometry& face, const Vec3& p) {
  FaceFoot out;
  if (!face.found || face.leaf >= program.leaves.size()) return out;
  const Own own(program.leaves[face.leaf].place);
  const brep::SurfaceFoot at = brep::foot_on(face.surface, own.point(p));
  if (!at.found) return out;
  out.found = true;
  out.point = own.point_back(at.point);
  out.normal = own.way_back(at.normal);
  return out;
}
```
<!-- context:end -->

## Connections
- [[FaceFoot]] - `references` [EXTRACTED]
- [[FaceGeometry]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cusp_side()]] - `calls` [INFERRED]
- [[prepare_torus_rings()]] - `calls` [INFERRED]
- [[querycurvature.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56