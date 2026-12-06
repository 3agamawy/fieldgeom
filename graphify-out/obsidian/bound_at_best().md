---
source_file: "include/fieldgeom/core/distance_class.h"
type: "code"
community: "Surface and Curve Kinds"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# bound_at_best()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[distance_class.h]] · [include/fieldgeom/core/distance_class.h:26](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/distance_class.h:26)

```cpp
// "A lower bound at best": a lower bound when the input is at least that, otherwise unknown.
constexpr DistanceKind bound_at_best(DistanceKind a) {
  return a == DistanceKind::Unknown ? DistanceKind::Unknown : DistanceKind::LowerBound;
}
```
<!-- context:end -->

## Connections
- [[dot-offset()_1]] - `calls` [INFERRED]
- [[dot-union_of()]] - `calls` [INFERRED]
- [[DistanceKind]] - `references` [EXTRACTED]
- [[distance_class.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds