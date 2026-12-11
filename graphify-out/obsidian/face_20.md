---
source_file: "include/fieldgeom/prim/primitive.h"
type: "code"
community: "Community 322"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.h]] · [include/fieldgeom/prim/primitive.h:32](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/primitive.h:32)

```cpp
  IVec3 closest;           // contains a point that is exactly on the surface: a nearest one
  Vec3 gradient;           // unit vector, the direction in which the distance grows fastest
  std::uint32_t face = 0;  // the face of the primitive that `closest` is on
```
<!-- context:end -->

## Connections
- [[Sample]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322