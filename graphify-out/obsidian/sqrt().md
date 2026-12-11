---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Community 322"
location: "L142"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_322
---

# sqrt()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:142](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:142)

```cpp
// The square root of the part of the interval that is not negative. Invalid if there is none.
inline Interval sqrt(const Interval& a) {
  return detail::from(IntervalMath<double>::sqrt(detail::ends(a)));
}
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[TEST()_30]] - `calls` [INFERRED]
- [[add_ellipse()]] - `calls` [INFERRED]
- [[box_of()]] - `calls` [INFERRED]
- [[box_value()]] - `calls` [INFERRED]
- [[capsule_value()]] - `calls` [INFERRED]
- [[cone_value()]] - `calls` [INFERRED]
- [[cross_edge()]] - `calls` [INFERRED]
- [[cylinder_value()]] - `calls` [INFERRED]
- [[ends()]] - `calls` [EXTRACTED]
- [[extent()]] - `calls` [INFERRED]
- [[foot()_3]] - `calls` [INFERRED]
- [[from()]] - `calls` [EXTRACTED]
- [[in_ruled()]] - `calls` [INFERRED]
- [[in_torus()]] - `calls` [INFERRED]
- [[interval.h]] - `contains` [EXTRACTED]
- [[nearest_on()_2]] - `calls` [INFERRED]
- [[nearest_on_circle()]] - `calls` [INFERRED]
- [[nearest_on_ellipse()]] - `calls` [INFERRED]
- [[nearest_on_line()]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[normal_at()]] - `calls` [INFERRED]
- [[plane_value()]] - `calls` [INFERRED]
- [[point_at()_2]] - `calls` [INFERRED]
- [[quadratic()]] - `calls` [INFERRED]
- [[rad()]] - `calls` [INFERRED]
- [[rho_of()]] - `calls` [INFERRED]
- [[sphere_value()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [EXTRACTED]
- [[stretch_box()]] - `calls` [INFERRED]
- [[torus_value()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_322