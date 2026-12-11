---
source_file: "tests/prim_support.h"
type: "code"
community: "Community 219"
location: "L62"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_219
---

# random_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[prim_support.h]] · [tests/prim_support.h:62](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:62)

```cpp
inline Vec3 random_point(std::mt19937_64& rng, double reach) {
  return {between(rng, -reach, reach), between(rng, -reach, reach), between(rng, -reach, reach)};
}
```
<!-- context:end -->

## Connections
- [[TEST()_16]] - `calls` [INFERRED]
- [[TEST()_17]] - `calls` [INFERRED]
- [[TEST()_13]] - `calls` [INFERRED]
- [[TEST()_11]] - `calls` [INFERRED]
- [[TEST()_25]] - `calls` [INFERRED]
- [[TEST()_22]] - `calls` [INFERRED]
- [[TEST()_32]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[between()]] - `calls` [EXTRACTED]
- [[expect_distance()]] - `calls` [INFERRED]
- [[mt19937_64_5]] - `references` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]
- [[query_point()]] - `calls` [INFERRED]
- [[query_points()]] - `calls` [EXTRACTED]
- [[random_direction()]] - `calls` [INFERRED]
- [[random_frame()_1]] - `calls` [INFERRED]
- [[random_frame()]] - `calls` [INFERRED]
- [[random_part()]] - `calls` [INFERRED]
- [[random_spline()]] - `calls` [INFERRED]
- [[solid_points()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_219