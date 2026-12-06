---
source_file: "include/fieldgeom/core/distance_class.h"
type: "code"
community: "Surface and Curve Kinds"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# to_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[distance_class.h]] · [include/fieldgeom/core/distance_class.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/distance_class.h:30)

```cpp
constexpr const char* to_string(DistanceKind k) {
  switch (k) {
    case DistanceKind::Exact:
      return "exact";
    case DistanceKind::LowerBound:
      return "lower bound";
    case DistanceKind::Unknown:
      return "unknown";
  }
  return "?";
}
```
<!-- context:end -->

## Connections
- [[DistanceKind]] - `references` [EXTRACTED]
- [[distance_class.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds