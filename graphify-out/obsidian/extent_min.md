---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 61"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_61
---

# extent_min

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:71](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:71)

```cpp
  bool has_extent = false;  // false: the model has no vertex
  Vec3 extent_min;          // the box of the vertices. Curved faces can reach beyond it
```
<!-- context:end -->

## Connections
- [[ModelCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_61