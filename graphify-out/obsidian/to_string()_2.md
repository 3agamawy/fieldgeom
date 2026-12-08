---
source_file: "src/brep/model.cpp"
type: "code"
community: "Community 50"
location: "L5"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_50
---

# to_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepmodel.cpp]] · [src/brep/model.cpp:5](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/model.cpp:5)

```cpp
const char* to_string(SurfaceKind k) noexcept {
  switch (k) {
    case SurfaceKind::Plane:
      return "plane";
    case SurfaceKind::Cylinder:
      return "cylinder";
    case SurfaceKind::Cone:
      return "cone";
    case SurfaceKind::Sphere:
      return "sphere";
    case SurfaceKind::Torus:
      return "torus";
    case SurfaceKind::BSpline:
      return "b_spline";
    case SurfaceKind::Revolution:
      return "revolution";
    case SurfaceKind::Extrusion:
      return "extrusion";
    case SurfaceKind::Unsupported:
      return "unsupported";
  }
  return "unknown";
}
```
<!-- context:end -->

## Connections
- [[CurveKind]] - `references` [EXTRACTED]
- [[SurfaceKind]] - `references` [EXTRACTED]
- [[TEST()_30]] - `calls` [INFERRED]
- [[TEST()_13]] - `calls` [INFERRED]
- [[TEST()_29]] - `calls` [INFERRED]
- [[agrees_with_its_formula()]] - `calls` [INFERRED]
- [[brepmodel.cpp]] - `contains` [EXTRACTED]
- [[compare()_1]] - `calls` [INFERRED]
- [[report_text()]] - `calls` [INFERRED]
- [[write_census()]] - `calls` [INFERRED]
- [[write_diagnostics()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_50