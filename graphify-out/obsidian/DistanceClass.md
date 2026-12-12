---
source_file: "include/fieldgeom/core/distance_class.h"
type: "code"
community: "Community 79"
location: "L16"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_79
---

# DistanceClass

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::DistanceClass` · in [[distance_class.h]] · [include/fieldgeom/core/distance_class.h:16](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/distance_class.h:16)

```cpp
struct DistanceClass {
  DistanceKind outside = DistanceKind::Exact;
  DistanceKind inside = DistanceKind::Exact;
  double lipschitz = 1.0;  // the field changes by at most this much per mm
  bool complete = true;    // false when part of the boundary is known only by a bounding volume
  friend constexpr bool operator==(const DistanceClass&, const DistanceClass&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-distance_class()_1]] - `references` [EXTRACTED]
- [[dot-input()]] - `references` [EXTRACTED]
- [[dot-of()]] - `references` [EXTRACTED]
- [[dot-offset()_1]] - `references` [EXTRACTED]
- [[dot-rule()]] - `references` [EXTRACTED]
- [[dot-swapped()]] - `references` [EXTRACTED]
- [[dot-union_of()]] - `references` [EXTRACTED]
- [[Classifier]] - `references` [EXTRACTED]
- [[DistanceKind]] - `references` [EXTRACTED]
- [[Graphclassify()]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[complete_7]] - `defines` [EXTRACTED]
- [[distance_class.h]] - `contains` [EXTRACTED]
- [[inside_3]] - `defines` [EXTRACTED]
- [[lipschitz]] - `defines` [EXTRACTED]
- [[no_promise()]] - `references` [EXTRACTED]
- [[outside_6]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_79