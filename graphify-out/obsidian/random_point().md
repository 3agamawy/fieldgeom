---
source_file: "tests/prim_support.h"
type: "code"
community: "Community 122"
location: "L62"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_122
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
- [[TEST()_3]] - `calls` [INFERRED]
- [[TEST()_12]] - `calls` [INFERRED]
- [[TEST()_17]] - `calls` [INFERRED]
- [[TEST()_10]] - `calls` [INFERRED]
- [[TEST()]] - `calls` [INFERRED]
- [[TEST()_2]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[between()]] - `calls` [EXTRACTED]
- [[mt19937_64_1]] - `references` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]
- [[query_points()]] - `calls` [EXTRACTED]
- [[random_frame()_1]] - `calls` [INFERRED]
- [[random_part()]] - `calls` [INFERRED]
- [[solid_points()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_122