---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Community 74"
location: "L138"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_74
---

# sqr()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:138](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:138)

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
- [[Interval]] - `references` [EXTRACTED]
- [[TEST()_14]] - `calls` [INFERRED]
- [[box_foot()]] - `calls` [INFERRED]
- [[box_value()]] - `calls` [INFERRED]
- [[capsule_value()]] - `calls` [INFERRED]
- [[cone_foot()]] - `calls` [INFERRED]
- [[cone_value()]] - `calls` [INFERRED]
- [[cylinder_foot()]] - `calls` [INFERRED]
- [[cylinder_value()]] - `calls` [INFERRED]
- [[down()]] - `calls` [EXTRACTED]
- [[finish_placement()]] - `calls` [INFERRED]
- [[interval.h]] - `contains` [EXTRACTED]
- [[is()]] - `calls` [EXTRACTED]
- [[offer_cap()]] - `calls` [INFERRED]
- [[plane_value()]] - `calls` [INFERRED]
- [[rad()]] - `calls` [INFERRED]
- [[rho_of()]] - `calls` [INFERRED]
- [[sphere_value()]] - `calls` [INFERRED]
- [[sqr_norm()]] - `calls` [INFERRED]
- [[torus_value()]] - `calls` [INFERRED]
- [[up()]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_74