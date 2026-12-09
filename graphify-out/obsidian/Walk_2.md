---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 264"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_264
---

# Walk

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:52](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:52)

```cpp
  Features,  // from the nearest face, edge or vertex
  Rays,      // by counting crossings along a ray, because the nearest feature could not tell
  Walk       // from another point with no surface between the two, because rays could not tell
};
```
<!-- context:end -->

## Connections
- [[SignBy]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_264