---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 122"
location: "L160"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# reach

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:160](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:160)

```cpp
  double flip = 1.0;   // -1: the solid is written inside out
  double slack = 0.0;  // added to both ends of every distance: tolerance and frame rounding
  double reach = 0.0;  // the largest coordinate of the solid, for that rounding
```
<!-- context:end -->

## Connections
- [[FaceSetData]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122