---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Web Stack Licences"
location: "L87"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# BSplineCurve

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::BSplineCurve` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:87](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:87)

```cpp
// A B-spline curve: `points.size() + degree + 1` knots, not decreasing. It runs over
// [knots[degree], knots[points.size()]]. `weights` is empty for a polynomial curve.
struct BSplineCurve {
  std::uint32_t degree = 1;
  std::vector<Vec3> points;
  std::vector<double> weights;
  std::vector<double> knots;
};
```
<!-- context:end -->

## Connections
- [[Model]] - `references` [EXTRACTED]
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - `rationale_for` [INFERRED]
- [[Unverified the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves]] - `references` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[by_definition()]] - `references` [EXTRACTED]
- [[circle()]] - `references` [EXTRACTED]
- [[cubic()]] - `references` [EXTRACTED]
- [[cut()]] - `references` [EXTRACTED]
- [[degree_1]] - `defines` [EXTRACTED]
- [[high()_1]] - `references` [EXTRACTED]
- [[high()]] - `references` [EXTRACTED]
- [[is_closed()]] - `references` [EXTRACTED]
- [[knots_1]] - `defines` [EXTRACTED]
- [[low()_1]] - `references` [EXTRACTED]
- [[low()]] - `references` [EXTRACTED]
- [[one_spline_edge()]] - `references` [EXTRACTED]
- [[parameter_of()_1]] - `references` [EXTRACTED]
- [[point_at()_2]] - `references` [EXTRACTED]
- [[points_7]] - `defines` [EXTRACTED]
- [[quarter()]] - `references` [EXTRACTED]
- [[spline_polyline()]] - `references` [EXTRACTED]
- [[stretch()]] - `references` [EXTRACTED]
- [[uint32_t_30]] - `references` [EXTRACTED]
- [[uniform()]] - `references` [EXTRACTED]
- [[usable()]] - `references` [EXTRACTED]
- [[vector_52]] - `references` [EXTRACTED]
- [[weights_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Web_Stack_Licences