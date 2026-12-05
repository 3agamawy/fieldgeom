---
source_file: "tests/prim_support.h"
type: "code"
community: "Community 87"
location: "L59"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_87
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
- [[TEST()_13]] - `calls` [INFERRED]
- [[TEST()_2]] - `calls` [INFERRED]
- [[TEST()_3]] - `calls` [INFERRED]
- [[mt19937_64_1]] - `references` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]
- [[random_frame()]] - `calls` [INFERRED]
- [[random_part()]] - `calls` [INFERRED]
- [[random_point()]] - `calls` [EXTRACTED]
- [[random_tree()]] - `calls` [INFERRED]
- [[unit()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_87