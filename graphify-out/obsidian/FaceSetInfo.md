---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Assembly Reader"
location: "L24"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# FaceSetInfo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSetInfo` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:24](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:24)

```cpp
struct FaceSetInfo {
  std::uint32_t faces = 0;       // faces of the solid
  std::uint32_t exact = 0;       // evaluated exactly
  std::uint32_t bound_only = 0;  // not evaluated: only a box that contains the face is known
  std::uint32_t unbounded = 0;   // not even a box. Then no query of this solid has an answer
  bool closed = false;           // every shell is closed, so inside and outside exist
  bool inside_out = false;       // the faces point into the material: read the other way round
  double tolerance = 0.0;        // the largest gap measured in the solid, in mm
  Box3 bounds;                   // contains the whole surface. Infinite when a face has no box
  // The content hash of everything the answers depend on: the geometry of the solid, the
  // numbers of its faces and the tolerance. Not the names or where a file kept its entities.
  // A FaceSet node of a graph names its solid by this.
  Digest id{};
};
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Digest]] - `references` [EXTRACTED]
- [[FaceSetData]] - `references` [EXTRACTED]
- [[FaceSetinfo()]] - `references` [EXTRACTED]
- [[bound_only_2]] - `defines` [EXTRACTED]
- [[bounds]] - `defines` [EXTRACTED]
- [[closed_2]] - `defines` [EXTRACTED]
- [[exact_2]] - `defines` [EXTRACTED]
- [[face_set.h]] - `contains` [EXTRACTED]
- [[faces_6]] - `defines` [EXTRACTED]
- [[id_10]] - `defines` [EXTRACTED]
- [[inside_out]] - `defines` [EXTRACTED]
- [[tolerance]] - `defines` [EXTRACTED]
- [[uint32_t_6]] - `references` [EXTRACTED]
- [[unbounded]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader