---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 17"
location: "L175"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_17
---

# face_normal()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:175](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:175)

```cpp
// The normal of the face's surface at its point nearest to x, for every x in the box. False where
// there is none or it cannot be told.
inline bool face_normal(const PFace& f, const IVec3& x, IVec3& normal) {
  return f.free == nullptr ? normal_at(f.g, x, normal)
                           : f.free->normal_near(x.mid(), rad(x), normal);
}
```
<!-- context:end -->

## Connections
- [[dot-corners()_1]] - `calls` [INFERRED]
- [[dot-edge_entries()]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[FaceSeteval()]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [INFERRED]
- [[edge_sign()]] - `calls` [INFERRED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[follow_ray()]] - `calls` [INFERRED]
- [[normal_at()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_17