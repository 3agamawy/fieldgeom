---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 264"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_264
---

# FaceSetInfo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSetInfo` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:27](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:27)

```cpp
struct FaceSetInfo {
  std::uint32_t faces = 0;        // faces of the solid
  std::uint32_t model_faces = 0;  // faces of the whole model: an answer's face number is below this
  std::uint32_t exact = 0;        // evaluated
  std::uint32_t freeform = 0;     // of those, the ones evaluated as patches (brep/patch.h)
  std::uint32_t bound_only = 0;   // not evaluated: only a box that contains the face is known
  std::uint32_t unbounded = 0;    // not even a box. Then no query of this solid has an answer
  bool closed = false;            // every shell is closed, so inside and outside exist
  // The surface was found to pass through itself, as that of a coil spring whose turns overlap. The
  // solid is then read as one body: inside is where the surface goes around a point at least once.
  bool crossing = false;
  bool inside_out = false;  // the faces point into the material: read the other way round
  double tolerance = 0.0;   // the largest gap measured in the solid, in mm
  Box3 bounds;              // contains the whole surface. Infinite when a face has no box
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
- [[bounds_1]] - `defines` [EXTRACTED]
- [[closed_4]] - `defines` [EXTRACTED]
- [[crossing_2]] - `defines` [EXTRACTED]
- [[exact_7]] - `defines` [EXTRACTED]
- [[face_set.h]] - `contains` [EXTRACTED]
- [[faces_11]] - `defines` [EXTRACTED]
- [[freeform_1]] - `defines` [EXTRACTED]
- [[id_9]] - `defines` [EXTRACTED]
- [[inside_out]] - `defines` [EXTRACTED]
- [[model_faces]] - `defines` [EXTRACTED]
- [[tolerance_4]] - `defines` [EXTRACTED]
- [[uint32_t_53]] - `references` [EXTRACTED]
- [[unbounded]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_264