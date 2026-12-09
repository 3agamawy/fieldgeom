---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 318"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_318
---

# sense

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:95](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:95)

```cpp
  std::vector<Box3> parts;  // freeform: boxes that together hold the face
  double sense = 1.0;       // +1: the face's normal is its surface's normal. -1: the opposite
```
<!-- context:end -->

## Connections
- [[PFace]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_318