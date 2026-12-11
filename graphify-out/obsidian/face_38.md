---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 91"
location: "L176"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_91
---

# face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:176](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:176)

```cpp
    double gap;          // in mm, at most info.tolerance
    Box3 box;            // holds the face, or everything when it has no box
    std::uint32_t face;  // index into `faces`
```
<!-- context:end -->

## Connections
- [[Loose]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_91