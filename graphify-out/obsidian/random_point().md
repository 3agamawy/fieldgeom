---
source_file: "tests/prim_support.h"
type: "code"
community: "Community 87"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_87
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
- [[TEST()_13]] - `calls` [INFERRED]
- [[TEST()_2]] - `calls` [INFERRED]
- [[TEST()_3]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[between()]] - `calls` [EXTRACTED]
- [[mt19937_64_1]] - `references` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]
- [[query_points()]] - `calls` [EXTRACTED]
- [[random_frame()]] - `calls` [INFERRED]
- [[random_part()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_87