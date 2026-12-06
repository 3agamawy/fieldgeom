---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Fixture Solid Builders"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# KnownPoint

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::KnownPoint` · in [[face_set_data.h]] · [src/brep/face_set_data.h:66](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:66)

```cpp
// A direction from the centre of a sphere whose side of the face is known.
struct KnownPoint {
  Vec3 point;
  bool inside = false;
};
```
<!-- context:end -->

## Connections
- [[PFace]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[inside]] - `defines` [EXTRACTED]
- [[point_6]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders