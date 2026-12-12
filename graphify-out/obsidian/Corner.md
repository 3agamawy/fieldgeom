---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 424"
location: "L118"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_424
---

# Corner

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::dfm::Corner` · in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:118](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:118)

```cpp
// ----------------------------------------------------------------- inside corners and the tool
struct Corner {
  bool sharp = false;   // an edge between two faces. Otherwise a hollow round face
  double radius = 0.0;  // 0 for a sharp one
  PatchId a;
  PatchId b;  // sharp: the second face. Round: none
  Vec3 at;
  bool fits = false;  // the tool gets into it
  std::uint32_t points = 0;
};
```
<!-- context:end -->

## Connections
- [[Corners]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[a_12]] - `defines` [EXTRACTED]
- [[at_29]] - `defines` [EXTRACTED]
- [[b_11]] - `defines` [EXTRACTED]
- [[dfm.h]] - `contains` [EXTRACTED]
- [[fits]] - `defines` [EXTRACTED]
- [[points_26]] - `defines` [EXTRACTED]
- [[radius_12]] - `defines` [EXTRACTED]
- [[sharp]] - `defines` [EXTRACTED]
- [[uint32_t_82]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_424