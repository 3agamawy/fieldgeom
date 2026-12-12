---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Community 322"
location: "L127"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_322
---

# sqr()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:127](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:127)

```cpp
// The square. Unlike a * a it knows both factors are the same number, so it is never negative.
inline Interval sqr(const Interval& a) {
  if (detail::is(a, 0.0)) {
    return a;
  }
  const double l = a.lo() * a.lo();
  const double h = a.hi() * a.hi();
  if (a.lo() >= 0.0) {
    return {std::max(0.0, detail::down(l)), detail::up(h)};
  }
  if (a.hi() <= 0.0) {
    return {std::max(0.0, detail::down(h)), detail::up(l)};
  }
  return {0.0, detail::up(std::max(l, h))};
}
```
<!-- context:end -->

## Connections
- [[dot-sampled()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[TEST()_39]] - `calls` [INFERRED]
- [[add_ellipse()]] - `calls` [INFERRED]
- [[add_hyperbola()]] - `calls` [INFERRED]
- [[add_parabola()]] - `calls` [INFERRED]
- [[along_move()]] - `calls` [INFERRED]
- [[away()_1]] - `calls` [INFERRED]
- [[box_foot()]] - `calls` [INFERRED]
- [[box_of()_2]] - `calls` [INFERRED]
- [[box_value()]] - `calls` [INFERRED]
- [[capsule_value()]] - `calls` [INFERRED]
- [[cone_foot()]] - `calls` [INFERRED]
- [[cone_value()]] - `calls` [INFERRED]
- [[cross_edge()]] - `calls` [INFERRED]
- [[cylinder_foot()]] - `calls` [INFERRED]
- [[cylinder_value()]] - `calls` [INFERRED]
- [[down()]] - `calls` [EXTRACTED]
- [[extent()]] - `calls` [INFERRED]
- [[finish_placement()]] - `calls` [INFERRED]
- [[foot()_4]] - `calls` [INFERRED]
- [[in_ruled()]] - `calls` [INFERRED]
- [[in_torus()]] - `calls` [INFERRED]
- [[interval.h]] - `contains` [EXTRACTED]
- [[is()_1]] - `calls` [EXTRACTED]
- [[level()]] - `calls` [INFERRED]
- [[nearest_on()_1]] - `calls` [INFERRED]
- [[nearest_on_circle()]] - `calls` [INFERRED]
- [[nearest_on_ellipse()]] - `calls` [INFERRED]
- [[nearest_on_line()]] - `calls` [INFERRED]
- [[normal_at()]] - `calls` [INFERRED]
- [[offer_cap()]] - `calls` [INFERRED]
- [[on_path()]] - `calls` [INFERRED]
- [[plane_value()]] - `calls` [INFERRED]
- [[point_at()_2]] - `calls` [INFERRED]
- [[quadratic()_1]] - `calls` [INFERRED]
- [[rad()]] - `calls` [INFERRED]
- [[ray_hits()]] - `calls` [INFERRED]
- [[rho_of()]] - `calls` [INFERRED]
- [[short_arc()]] - `calls` [INFERRED]
- [[sphere_value()]] - `calls` [INFERRED]
- [[sqr_norm()]] - `calls` [INFERRED]
- [[stage_distance()]] - `calls` [INFERRED]
- [[stretch_box()]] - `calls` [INFERRED]
- [[torus_value()]] - `calls` [INFERRED]
- [[up()]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_322