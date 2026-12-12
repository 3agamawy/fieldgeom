---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 415"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_415
---

# Wall

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::dfm::Wall` · in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:81](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:81)

```cpp
// ---------------------------------------------------------------------------- wall thickness
struct Wall {
  bool found = false;
  double thickness = 0.0;  // along the inward normal, to the face on the other side
  double bound = 0.0;      // the true way through is within this of `thickness`
  Vec3 from;               // the point of the surface asked about
  Vec3 to;                 // where the line leaves the material
  PatchId face;
  PatchId opposite;
  std::string why;  // not found: why
};
```
<!-- context:end -->

## Connections
- [[PatchId]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bound_4]] - `defines` [EXTRACTED]
- [[dfm.h]] - `contains` [EXTRACTED]
- [[face_31]] - `defines` [EXTRACTED]
- [[found_11]] - `defines` [EXTRACTED]
- [[from_10]] - `defines` [EXTRACTED]
- [[opposite]] - `defines` [EXTRACTED]
- [[string_115]] - `references` [EXTRACTED]
- [[thickness]] - `defines` [EXTRACTED]
- [[to_9]] - `defines` [EXTRACTED]
- [[why_6]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_415