---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 56"
location: "L88"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_56
---

# .in_trim()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::in_trim` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:88](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:88)

```cpp
  // Is the surface point nearest to q inside the face? `face` is an index into Model::faces.
  // Maybe: too close to the face's boundary to tell, or the face is not evaluated.
  Tri in_trim(std::uint32_t face, const Vec3& q) const;
```
<!-- context:end -->

## Connections
- [[FaceSet_1]] - `method` [EXTRACTED]
- [[by_rays()]] - `calls` [INFERRED]
- [[hit_face()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_56