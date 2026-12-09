---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 264"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_264
---

# SignBy

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::SignBy` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:47](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:47)

```cpp
// How the sign of a result was found.
enum class SignBy : std::uint8_t {
  None,      // not found: the value spans both signs
  Surface,   // the point is on the surface within the bound, so no sign is needed
  Features,  // from the nearest face, edge or vertex
  Rays,      // by counting crossings along a ray, because the nearest feature could not tell
  Walk       // from another point with no surface between the two, because rays could not tell
};
```
<!-- context:end -->

## Connections
- [[FaceSetSample]] - `references` [EXTRACTED]
- [[Features_4]] - `case_of` [EXTRACTED]
- [[None_2]] - `case_of` [EXTRACTED]
- [[Rays]] - `case_of` [EXTRACTED]
- [[Surface_17]] - `case_of` [EXTRACTED]
- [[Walk_2]] - `case_of` [EXTRACTED]
- [[face_set.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_264