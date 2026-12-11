---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 264"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_264
---

# gaps

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:75](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:75)

```cpp
  // What the file's gaps add to both ends of `value` here, in mm: twice the largest gap of the
  // faces that could be the nearest, and the rounding of frames (docs/specs/P2.md, section 14).
  double gaps = 0.0;
```
<!-- context:end -->

## Connections
- [[FaceSetSample]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_264