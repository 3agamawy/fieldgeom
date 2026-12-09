---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 274"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_274
---

# Surface

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Surface` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:78](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:78)

```cpp
struct Surface {
  SurfaceKind kind = SurfaceKind::Unsupported;
  Frame3 frame;
  // Cylinder, sphere: {r}. Cone: {r, half angle}. Torus: {R, r}.
  std::array<double, 4> params{};
  // BSpline: index into Model::spline_surfaces, or kNoIndex when its data could not be read.
  std::uint32_t spline = kNoIndex;
  // Revolution, Extrusion: the curve that is swept, an index into Model::curves. A revolution
  // turns it about the frame's z axis, and its normal is (the way it turns) x (the way the curve
  // runs). An extrusion moves it along the frame's z, and its normal is (the way the curve runs)
  // x z.
  std::uint32_t curve = kNoIndex;
  SourceRef source;
  // For a B-spline surface: a box that holds the whole surface, when the importer could establish
  // one. It lies inside the box of its control points as long as every weight is positive. It is
  // what is left of a face that cannot be evaluated: without a box nothing says how far it reaches.
  bool boxed = false;
  Box3 box;
};
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[SurfaceKind]] - `references` [EXTRACTED]
- [[array_10]] - `references` [EXTRACTED]
- [[box_15]] - `defines` [EXTRACTED]
- [[boxed_1]] - `defines` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[curve_12]] - `defines` [EXTRACTED]
- [[frame_5]] - `defines` [EXTRACTED]
- [[kind_17]] - `defines` [EXTRACTED]
- [[params_3]] - `defines` [EXTRACTED]
- [[source_10]] - `defines` [EXTRACTED]
- [[spline_1]] - `defines` [EXTRACTED]
- [[uint32_t_42]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_274