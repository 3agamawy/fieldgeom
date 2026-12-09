---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 152"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_152
---

# extent_max

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:95](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:95)

```cpp
  bool has_extent = false;  // false: the model has no vertex
  Vec3 extent_min;          // the box of the vertices. Curved faces can reach beyond it
  Vec3 extent_max;
```
<!-- context:end -->

## Connections
- [[ModelCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_152