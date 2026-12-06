---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Fixture Solid Builders"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# PFace

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PFace` · in [[face_set_data.h]] · [src/brep/face_set_data.h:71](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:71)

```cpp
struct PFace {
  std::uint32_t model_face = kNoIndex;
  bool exact = false;  // evaluated. Otherwise only the box counts
  bool boxed = false;  // `box` contains the whole face
  SurfaceGeom g;
  double sense = 1.0;  // +1: the face's normal is its surface's normal. -1: the opposite
  // The edges that bound the face, seams left out. Empty: the face is the whole surface.
  std::vector<TrimUse> trim;
  std::vector<KnownPoint> known;  // sphere: where the arcs of the trim test end
  // Torus: the face is a rectangle in the two angles. `around` is its part of the turn about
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
- [[box_5]] - `defines` [EXTRACTED]
- [[boxed]] - `defines` [EXTRACTED]
- [[exact_3]] - `defines` [EXTRACTED]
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
- [[sense]] - `defines` [EXTRACTED]
- [[trim]] - `defines` [EXTRACTED]
- [[tube]] - `defines` [EXTRACTED]
- [[uint32_t_27]] - `references` [EXTRACTED]
- [[vector_46]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders