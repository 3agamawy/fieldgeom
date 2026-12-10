---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 157"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# box

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:63)

```cpp
  std::uint8_t uses = 0;  // more than 2: the surface touches itself along the edge. 255: or more
  bool seam = false;      // used twice by one face: it lies inside that face and bounds nothing
  Box3 box;               // contains the stretch and the two vertex points
```
<!-- context:end -->

## Connections
- [[PEdge]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157