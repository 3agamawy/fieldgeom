---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 318"
location: "L87"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_318
---

# PFace

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PFace` · in [[face_set_data.h]] · [src/brep/face_set_data.h:87](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:87)

```cpp
struct PFace {
  std::uint32_t model_face = kNoIndex;
  bool exact = false;  // evaluated. Otherwise only the box counts
  bool boxed = false;  // `box` contains the whole face
  SurfaceGeom g;
  // A freeform face. Then `g` says nothing, and neither do `known`, `around` and `tube`.
  std::shared_ptr<const PatchFace> free;
  std::vector<Box3> parts;  // freeform: boxes that together hold the face
  double sense = 1.0;       // +1: the face's normal is its surface's normal. -1: the opposite
  // The edges that bound the face, seams left out. Empty: the face is the whole surface.
  std::vector<TrimUse> trim;
  // Sphere: where the arcs of the trim test end. Torus: the same, for a face that is no
  // rectangle in the two angles. Empty on a torus: the face is that rectangle.
  std::vector<KnownPoint> known;
  // Torus: the face as a rectangle in the two angles. `around` is its part of the turn about
  // the axis, `tube` its part of the turn about the tube's centre circle.
  Stretch around;
  Stretch tube;
  // Cone: whether the apex belongs to the face, decided once from how often the boundary goes
  // around the axis, and how near the boundary comes to the apex. A point of the surface nearer
  // to the apex than `apex_clear` is on the apex's side.
  Tri apex = Tri::Maybe;
  double apex_clear = 0.0;
  Box3 box;
  // The hierarchy over `trim`, for a face with many edges. Empty: the edges are gone through one
  // by one. nodes[0] is the root, and `order` holds positions in `trim`.
  std::vector<Node> nodes;
  std::vector<std::uint32_t> order;
};
```
<!-- context:end -->

## Connections
- [[dot-corners()_3]] - `references` [EXTRACTED]
- [[dot-face()_3]] - `references` [EXTRACTED]
- [[dot-freeform()]] - `references` [EXTRACTED]
- [[dot-freeform()_1]] - `references` [EXTRACTED]
- [[dot-tip()]] - `references` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[FaceSetData]] - `references` [EXTRACTED]
- [[KnownPoint]] - `references` [EXTRACTED]
- [[Node_1]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[TrimUse]] - `references` [EXTRACTED]
- [[apex_2]] - `defines` [EXTRACTED]
- [[apex_clear]] - `defines` [EXTRACTED]
- [[around_1]] - `defines` [EXTRACTED]
- [[box_14]] - `defines` [EXTRACTED]
- [[boxed_1]] - `defines` [EXTRACTED]
- [[corners_of()]] - `references` [EXTRACTED]
- [[cusp_side()]] - `references` [EXTRACTED]
- [[exact_5]] - `defines` [EXTRACTED]
- [[face_normal()]] - `references` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[for_edges()]] - `references` [EXTRACTED]
- [[free]] - `defines` [EXTRACTED]
- [[g_2]] - `defines` [EXTRACTED]
- [[in_plane()]] - `references` [EXTRACTED]
- [[in_ruled()]] - `references` [EXTRACTED]
- [[in_sphere()]] - `references` [EXTRACTED]
- [[in_torus()]] - `references` [EXTRACTED]
- [[in_trim()]] - `references` [EXTRACTED]
- [[known_3]] - `defines` [EXTRACTED]
- [[left_of()]] - `references` [EXTRACTED]
- [[model_face]] - `defines` [EXTRACTED]
- [[nodes_5]] - `defines` [EXTRACTED]
- [[odd()]] - `references` [EXTRACTED]
- [[order]] - `defines` [EXTRACTED]
- [[parts_4]] - `defines` [EXTRACTED]
- [[prepare_sphere()]] - `references` [EXTRACTED]
- [[prepare_torus()]] - `references` [EXTRACTED]
- [[prepare_torus_rings()]] - `references` [EXTRACTED]
- [[round_edges()]] - `references` [EXTRACTED]
- [[sense_2]] - `defines` [EXTRACTED]
- [[shared_ptr_23]] - `references` [EXTRACTED]
- [[side_by_nearest()]] - `references` [EXTRACTED]
- [[torus_along_ring()]] - `references` [EXTRACTED]
- [[torus_to_ring()]] - `references` [EXTRACTED]
- [[trim_1]] - `defines` [EXTRACTED]
- [[try_edges()]] - `references` [EXTRACTED]
- [[tube_2]] - `defines` [EXTRACTED]
- [[uint32_t_83]] - `references` [EXTRACTED]
- [[vector_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_318