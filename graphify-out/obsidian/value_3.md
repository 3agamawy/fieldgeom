---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 264"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_264
---

# value

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:58](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:58)

```cpp
  // With d the true signed distance to the solid: d >= value.lo() when lower_ok, and
  // d <= value.hi() when upper_ok. Both are set unless a face that is not evaluated may be the
  // nearest one, or the solid is not closed. Where the surface passes through itself one of them
  // may be set alone: the nearest piece of the surface can lie inside the material, and the
  // boundary is then farther away than that piece.
  Interval value;
```
<!-- context:end -->

## Connections
- [[FaceSetSample]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_264