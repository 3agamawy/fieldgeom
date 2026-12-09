---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 354"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_354
---

# BSplineSurface

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::BSplineSurface` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:100](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:100)

```cpp
// A B-spline surface. Its control points are written row after row: u grows from row to row, and
// v within a row. `weights` is empty for a polynomial surface.
struct BSplineSurface {
  std::uint32_t degree_u = 1;
  std::uint32_t degree_v = 1;
  std::uint32_t rows = 0;
  std::vector<Vec3> points;
  std::vector<double> weights;
  std::vector<double> knots_u;  // rows + degree_u + 1 of them, not decreasing
  std::vector<double> knots_v;
};
```
<!-- context:end -->

## Connections
- [[Model]] - `references` [EXTRACTED]
- [[Readersurface_box()]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[alone()]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[by_definition()_1]] - `references` [EXTRACTED]
- [[degree_u]] - `defines` [EXTRACTED]
- [[degree_v]] - `defines` [EXTRACTED]
- [[from_spline()]] - `references` [EXTRACTED]
- [[knots_u]] - `defines` [EXTRACTED]
- [[knots_v]] - `defines` [EXTRACTED]
- [[points_14]] - `defines` [EXTRACTED]
- [[rows]] - `defines` [EXTRACTED]
- [[sheet()]] - `references` [EXTRACTED]
- [[uint32_t_40]] - `references` [EXTRACTED]
- [[vector_50]] - `references` [EXTRACTED]
- [[weights_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_354