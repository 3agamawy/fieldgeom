---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 70"
location: "L124"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_70
---

# BSplineCurve

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::BSplineCurve` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:124](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:124)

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
- [[add_spline()]] - `references` [EXTRACTED]
- [[append()]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[by_definition()_1]] - `references` [EXTRACTED]
- [[circle()]] - `references` [EXTRACTED]
- [[circle_spline()]] - `references` [EXTRACTED]
- [[cubic()]] - `references` [EXTRACTED]
- [[degree_3]] - `defines` [EXTRACTED]
- [[high()]] - `references` [EXTRACTED]
- [[high()_1]] - `references` [EXTRACTED]
- [[inside_its_points()]] - `references` [EXTRACTED]
- [[is_closed()]] - `references` [EXTRACTED]
- [[knots_1]] - `defines` [EXTRACTED]
- [[low()_1]] - `references` [EXTRACTED]
- [[low()_2]] - `references` [EXTRACTED]
- [[one_spline_edge()]] - `references` [EXTRACTED]
- [[parameter_of()_1]] - `references` [EXTRACTED]
- [[point_at()_3]] - `references` [EXTRACTED]
- [[points_34]] - `defines` [EXTRACTED]
- [[quarter()]] - `references` [EXTRACTED]
- [[random_spline()]] - `references` [EXTRACTED]
- [[refuse()_2]] - `references` [EXTRACTED]
- [[spline_at()]] - `references` [EXTRACTED]
- [[spline_polyline()]] - `references` [EXTRACTED]
- [[stretch()]] - `references` [EXTRACTED]
- [[uint32_t_36]] - `references` [EXTRACTED]
- [[uniform()]] - `references` [EXTRACTED]
- [[usable()_1]] - `references` [EXTRACTED]
- [[vector_59]] - `references` [EXTRACTED]
- [[weights_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_70