---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Model Check Results"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Model_Check_Results
---

# extent_max

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check.h]] · [include/fieldgeom/brep/check.h:60](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:60)

```cpp
  bool has_extent = false;  // false: the model has no vertex
  Vec3 extent_min;          // the box of the vertices. Curved faces can reach beyond it
  Vec3 extent_max;
```
<!-- context:end -->

## Connections
- [[ModelCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Model_Check_Results