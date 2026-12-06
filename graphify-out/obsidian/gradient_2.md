---
source_file: "include/fieldgeom/prim/primitive.h"
type: "code"
community: "Community 167"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_167
---

# gradient

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.h]] · [include/fieldgeom/prim/primitive.h:31](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/primitive.h:31)

```cpp
  Interval value;          // contains the exact signed distance
  IVec3 closest;           // contains a point that is exactly on the surface: a nearest one
  Vec3 gradient;           // unit vector, the direction in which the distance grows fastest
```
<!-- context:end -->

## Connections
- [[Sample]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_167