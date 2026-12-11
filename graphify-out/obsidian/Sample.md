---
source_file: "include/fieldgeom/prim/primitive.h"
type: "code"
community: "Community 364"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_364
---

# Sample

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::Sample` · in [[primitive.h]] · [include/fieldgeom/prim/primitive.h:28](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/primitive.h:28)

```cpp
struct Sample {
  Interval value;          // contains the exact signed distance
  IVec3 closest;           // contains a point that is exactly on the surface: a nearest one
  Vec3 gradient;           // unit vector, the direction in which the distance grows fastest
  std::uint32_t face = 0;  // the face of the primitive that `closest` is on
};
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[closest_3]] - `defines` [EXTRACTED]
- [[face_27]] - `defines` [EXTRACTED]
- [[gradient_4]] - `defines` [EXTRACTED]
- [[primitive.h]] - `contains` [EXTRACTED]
- [[uint32_t_67]] - `references` [EXTRACTED]
- [[value_12]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_364