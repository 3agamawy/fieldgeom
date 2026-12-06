---
source_file: "include/fieldgeom/query/query.h"
type: "code"
community: "Expected Shell Data"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# patch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[query.h]] · [include/fieldgeom/query/query.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/query/query.h:34)

```cpp
  double distance = 0.0;     // from p to the surface, mm, never negative
  double error_bound = 0.0;  // of the distance, with the meaning the status gives it
  eval::PatchId patch;       // the surface the point lies on
```
<!-- context:end -->

## Connections
- [[Closest]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data