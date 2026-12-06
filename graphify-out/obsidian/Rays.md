---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 166"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_166
---

# Rays

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:44](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:44)

```cpp
  Surface,   // the point is on the surface within the bound, so no sign is needed
  Features,  // from the nearest face, edge or vertex
  Rays       // by counting crossings along a ray, because the nearest feature could not tell
};
```
<!-- context:end -->

## Connections
- [[SignBy]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_166