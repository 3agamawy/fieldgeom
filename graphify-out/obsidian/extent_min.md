---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Model Check Results"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Model_Check_Results
---

# extent_min

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check.h]] · [include/fieldgeom/brep/check.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:59)

```cpp
  bool has_extent = false;  // false: the model has no vertex
  Vec3 extent_min;          // the box of the vertices. Curved faces can reach beyond it
```
<!-- context:end -->

## Connections
- [[ModelCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Model_Check_Results