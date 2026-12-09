---
source_file: "tests/prim_support.h"
type: "code"
community: "Community 207"
location: "L59"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_207
---

# between()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[prim_support.h]] · [tests/prim_support.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:59)

```cpp
inline double between(std::mt19937_64& rng, double lo, double hi) {
  return lo + (hi - lo) * unit(rng);
}
```
<!-- context:end -->

## Connections
- [[TEST()_32]] - `calls` [INFERRED]
- [[TEST()_14]] - `calls` [INFERRED]
- [[TEST()_16]] - `calls` [INFERRED]
- [[TEST()_21]] - `calls` [INFERRED]
- [[TEST()_22]] - `calls` [INFERRED]
- [[TEST()_1]] - `calls` [INFERRED]
- [[TEST()_18]] - `calls` [INFERRED]
- [[TEST()_10]] - `calls` [INFERRED]
- [[TEST()_23]] - `calls` [INFERRED]
- [[ask_refused()]] - `calls` [INFERRED]
- [[assembly_points()]] - `calls` [INFERRED]
- [[expect_distance()]] - `calls` [INFERRED]
- [[hyperbola_ref()]] - `calls` [INFERRED]
- [[mt19937_64_5]] - `references` [EXTRACTED]
- [[parabola_ref()]] - `calls` [INFERRED]
- [[prim_support.h]] - `contains` [EXTRACTED]
- [[query_point()]] - `calls` [INFERRED]
- [[random_case()]] - `calls` [INFERRED]
- [[random_direction()_1]] - `calls` [INFERRED]
- [[random_frame()_2]] - `calls` [INFERRED]
- [[random_frame()_1]] - `calls` [INFERRED]
- [[random_part()]] - `calls` [INFERRED]
- [[random_point()]] - `calls` [EXTRACTED]
- [[random_spline()]] - `calls` [INFERRED]
- [[random_surface()]] - `calls` [INFERRED]
- [[random_tree()]] - `calls` [INFERRED]
- [[random_turn()]] - `calls` [INFERRED]
- [[solid_points()]] - `calls` [INFERRED]
- [[spline_ref()]] - `calls` [INFERRED]
- [[unit()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_207