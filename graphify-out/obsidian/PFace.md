---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 25"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_25
---

# PFace

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PFace` · in [[face_set_data.h]] · [src/brep/face_set_data.h:76](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:76)

```cpp
struct PFace {
  std::uint32_t model_face = kNoIndex;
  bool exact = false;  // evaluated. Otherwise only the box counts
  bool boxed = false;  // `box` contains the whole face
  SurfaceGeom g;
  double sense = 1.0;  // +1: the face's normal is its surface's normal. -1: the opposite
  // The edges that bound the face, seams left out. Empty: the face is the whole surface.
  std::vector<TrimUse> trim;
  // Sphere: where the arcs of the trim test end. Torus: the same, for a face that is no
  // rectangle in the two angles. Empty on a torus: the face is that rectangle.
  std::vector<KnownPoint> known;
  // Torus: the face as a rectangle in the two angles. `around` is its part of the turn about
  // the axis, `tube` its part of the turn about the tube's centre circle.
  Stretch around;
  Stretch tube;
  Box3 box;
};
```
<!-- context:end -->

## Connections
- [[dot-corners()]] - `references` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[FaceSetData]] - `references` [EXTRACTED]
- [[KnownPoint]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[TrimUse]] - `references` [EXTRACTED]
- [[around]] - `defines` [EXTRACTED]
- [[box_4]] - `defines` [EXTRACTED]
- [[boxed]] - `defines` [EXTRACTED]
- [[exact_1]] - `defines` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[g_2]] - `defines` [EXTRACTED]
- [[in_plane()]] - `references` [EXTRACTED]
- [[in_ruled()]] - `references` [EXTRACTED]
- [[in_sphere()]] - `references` [EXTRACTED]
- [[in_torus()]] - `references` [EXTRACTED]
- [[in_trim()]] - `references` [EXTRACTED]
- [[known_1]] - `defines` [EXTRACTED]
- [[model_face]] - `defines` [EXTRACTED]
- [[odd()]] - `references` [EXTRACTED]
- [[prepare_sphere()]] - `references` [EXTRACTED]
- [[prepare_torus()]] - `references` [EXTRACTED]
- [[prepare_torus_rings()]] - `references` [EXTRACTED]
- [[round_edges()]] - `references` [EXTRACTED]
- [[sense]] - `defines` [EXTRACTED]
- [[side_by_nearest()]] - `references` [EXTRACTED]
- [[torus_along_ring()]] - `references` [EXTRACTED]
- [[torus_to_ring()]] - `references` [EXTRACTED]
- [[trim]] - `defines` [EXTRACTED]
- [[tube_1]] - `defines` [EXTRACTED]
- [[uint32_t_20]] - `references` [EXTRACTED]
- [[vector_30]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_25