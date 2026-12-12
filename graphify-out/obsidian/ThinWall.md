---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 433"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_433
---

# ThinWall

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::dfm::ThinWall` · in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:94](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:94)

```cpp
struct ThinWall {
  PatchId face;
  PatchId opposite;    // at the thinnest place
  double least = 0.0;  // the thinnest place found on the face
  double bound = 0.0;
  Vec3 at;
  std::uint32_t points = 0;  // points of the face that are under the thickness
};
```
<!-- context:end -->

## Connections
- [[PatchId]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[Walls]] - `references` [EXTRACTED]
- [[at_34]] - `defines` [EXTRACTED]
- [[bound_5]] - `defines` [EXTRACTED]
- [[dfm.h]] - `contains` [EXTRACTED]
- [[face_32]] - `defines` [EXTRACTED]
- [[least_3]] - `defines` [EXTRACTED]
- [[opposite_1]] - `defines` [EXTRACTED]
- [[points_29]] - `defines` [EXTRACTED]
- [[uint32_t_82]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_433