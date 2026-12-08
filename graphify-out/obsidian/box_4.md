---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 142"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_142
---

# box

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:61](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:61)

```cpp
  bool seam = false;  // used twice by one face: it lies inside that face and bounds nothing
  Box3 box;           // contains the stretch and the two vertex points
```
<!-- context:end -->

## Connections
- [[PEdge]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_142