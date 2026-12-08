---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 17"
location: "L103"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_17
---

# .in_trim()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::in_trim` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:103](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:103)

```cpp
  // Is the surface point nearest to q inside the face? `face` is an index into Model::faces.
  // Maybe: too close to the face's boundary to tell, or the face is not evaluated.
  Tri in_trim(std::uint32_t face, const Vec3& q) const;
```
<!-- context:end -->

## Connections
- [[dot-run()_4]] - `calls` [INFERRED]
- [[dot-tip()]] - `calls` [INFERRED]
- [[FaceSet_1]] - `method` [EXTRACTED]
- [[cusp_side()]] - `calls` [INFERRED]
- [[follow_ray()]] - `calls` [INFERRED]
- [[hit_face()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_17