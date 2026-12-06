---
source_file: "tests/prim_support.h"
type: "code"
community: "Community 93"
location: "L59"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_93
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
- [[TEST()_20]] - `calls` [INFERRED]
- [[TEST()_4]] - `calls` [INFERRED]
- [[TEST()_22]] - `calls` [INFERRED]
- [[TEST()_18]] - `calls` [INFERRED]
- [[TEST()_11]] - `calls` [INFERRED]
- [[TEST()_9]] - `calls` [INFERRED]
- [[TEST()_8]] - `calls` [INFERRED]
- [[assembly_points()]] - `calls` [INFERRED]
- [[mt19937_64_6]] - `references` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]
- [[random_case()]] - `calls` [INFERRED]
- [[random_direction()]] - `calls` [INFERRED]
- [[random_frame()]] - `calls` [INFERRED]
- [[random_frame()_1]] - `calls` [INFERRED]
- [[random_part()]] - `calls` [INFERRED]
- [[random_point()]] - `calls` [EXTRACTED]
- [[random_surface()]] - `calls` [INFERRED]
- [[random_tree()]] - `calls` [INFERRED]
- [[solid_points()]] - `calls` [INFERRED]
- [[unit()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_93