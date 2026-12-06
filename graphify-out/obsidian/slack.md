---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Assembly Reader"
location: "L113"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# slack

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:113](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:113)

```cpp
  double flip = 1.0;   // -1: the solid is written inside out
  double slack = 0.0;  // added to both ends of every distance: tolerance and frame rounding
```
<!-- context:end -->

## Connections
- [[FaceSetData]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader