---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L153"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Brief_Phases_and_Plan
---

# sqrt()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:153](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:153)

```cpp
// The square root of the part of the interval that is not negative. Invalid if there is none.
inline Interval sqrt(const Interval& a) {
  if (!(a.hi() >= 0.0)) {
    return Interval::invalid();
  }
  const double lo = a.lo() <= 0.0 ? 0.0 : std::max(0.0, detail::down(std::sqrt(a.lo())));
  return {lo, a.hi() == 0.0 ? 0.0 : detail::up(std::sqrt(a.hi()))};
}
```
<!-- context:end -->

## Connections
- [[dot-invalid()]] - `calls` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[TEST()_20]] - `calls` [INFERRED]
- [[add_ellipse()]] - `calls` [INFERRED]
- [[box_of()]] - `calls` [INFERRED]
- [[box_value()]] - `calls` [INFERRED]
- [[capsule_value()]] - `calls` [INFERRED]
- [[cone_value()]] - `calls` [INFERRED]
- [[cross_edge()]] - `calls` [INFERRED]
- [[cylinder_value()]] - `calls` [INFERRED]
- [[down()]] - `calls` [EXTRACTED]
- [[extent()]] - `calls` [INFERRED]
- [[finish_placement()]] - `calls` [INFERRED]
- [[foot()_1]] - `calls` [INFERRED]
- [[in_torus()]] - `calls` [INFERRED]
- [[interval.h]] - `contains` [EXTRACTED]
- [[nearest_on()_2]] - `calls` [INFERRED]
- [[nearest_on_circle()]] - `calls` [INFERRED]
- [[nearest_on_ellipse()]] - `calls` [INFERRED]
- [[nearest_on_line()]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[normal_at()]] - `calls` [INFERRED]
- [[plane_value()]] - `calls` [INFERRED]
- [[point_at()]] - `calls` [INFERRED]
- [[quadratic()]] - `calls` [INFERRED]
- [[rad()]] - `calls` [INFERRED]
- [[rho_of()]] - `calls` [INFERRED]
- [[root()]] - `calls` [INFERRED]
- [[sphere_value()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [EXTRACTED]
- [[stretch_box()]] - `calls` [INFERRED]
- [[torus_value()]] - `calls` [INFERRED]
- [[up()]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Brief_Phases_and_Plan