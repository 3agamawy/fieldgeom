---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 232"
location: "L24"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_232
---

# to_frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:24](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:24)

```cpp
// A point in the frame's own coordinates, and back. The frame is taken to be orthonormal, which
// the reader's frames are to within rounding. FaceSet covers that rounding in its bound.
inline IVec3 to_frame(const Frame3& f, const IVec3& p) {
  const IVec3 d = p - IVec3(f.origin);
  return {dot(d, IVec3(f.x)), dot(d, IVec3(f.y)), dot(d, IVec3(f.z))};
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[dot()_3]] - `calls` [INFERRED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[in_ruled()]] - `calls` [INFERRED]
- [[in_torus()]] - `calls` [INFERRED]
- [[torus_along_ring()]] - `calls` [INFERRED]
- [[torus_to_ring()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_232