---
source_file: "include/fieldgeom/core/distance_class.h"
type: "code"
community: "Expected Part Data"
location: "L24"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Part_Data
---

# weaker()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[distance_class.h]] · [include/fieldgeom/core/distance_class.h:24](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/distance_class.h:24)

```cpp
constexpr DistanceKind weaker(DistanceKind a, DistanceKind b) { return a < b ? b : a; }
```
<!-- context:end -->

## Connections
- [[dot-union_of()]] - `calls` [INFERRED]
- [[DistanceKind]] - `references` [EXTRACTED]
- [[distance_class.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Part_Data