---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 399"
location: "L156"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_399
---

# FaceReach

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::dfm::FaceReach` · in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:156](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:156)

```cpp
struct FaceReach {
  PatchId face;
  std::uint32_t points = 0;
  std::uint32_t reached = 0;
  double share() const {
    return points == 0 ? 0.0 : static_cast<double>(reached) / static_cast<double>(points);
  }
};
```
<!-- context:end -->

## Connections
- [[dot-share()_2]] - `method` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Reach_1]] - `references` [EXTRACTED]
- [[dfm.h]] - `contains` [EXTRACTED]
- [[face_29]] - `defines` [EXTRACTED]
- [[points_23]] - `defines` [EXTRACTED]
- [[reached]] - `defines` [EXTRACTED]
- [[uint32_t_82]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_399