---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 122"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# KnownPoint

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::KnownPoint` · in [[face_set_data.h]] · [src/brep/face_set_data.h:81](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:81)

```cpp
// A point of a sphere or of a torus whose side of the face is known.
struct KnownPoint {
  Vec3 point;
  bool inside = false;
  std::uint8_t ring = 0;  // torus: the ring the point lies on (trim.cpp)
};
```
<!-- context:end -->

## Connections
- [[PFace]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[inside]] - `defines` [EXTRACTED]
- [[point_3]] - `defines` [EXTRACTED]
- [[ring_1]] - `defines` [EXTRACTED]
- [[uint8_t_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122