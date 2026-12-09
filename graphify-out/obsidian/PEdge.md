---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 91"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_91
---

# PEdge

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PEdge` · in [[face_set_data.h]] · [src/brep/face_set_data.h:53](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:53)

```cpp
struct PEdge {
  Stretch st;  // of a line, a circle or an ellipse
  // An edge on a B-spline curve, a hyperbola or a parabola: its pieces in Data::curves. Then
  // `st` says nothing.
  std::uint32_t pieces = kNoIndex;
  std::uint32_t v0 = kNoIndex;                   // the vertex where the stretch starts
  std::uint32_t v1 = kNoIndex;                   // and where it ends
  std::uint32_t face[2] = {kNoIndex, kNoIndex};  // the faces that use it
  std::uint8_t uses = 0;  // more than 2: the surface touches itself along the edge. 255: or more
  bool seam = false;      // used twice by one face: it lies inside that face and bounds nothing
  Box3 box;               // contains the stretch and the two vertex points
};
```
<!-- context:end -->

## Connections
- [[dot-end_point()]] - `references` [EXTRACTED]
- [[dot-has_ends()]] - `references` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[FaceSetData]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[box_23]] - `defines` [EXTRACTED]
- [[chain_of()]] - `references` [EXTRACTED]
- [[cross_edge()]] - `references` [EXTRACTED]
- [[cross_pieces()]] - `references` [EXTRACTED]
- [[edge_sign()]] - `references` [EXTRACTED]
- [[face_38]] - `defines` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[for_edges()]] - `references` [EXTRACTED]
- [[middle_of()]] - `references` [EXTRACTED]
- [[nearest_on()_2]] - `references` [EXTRACTED]
- [[pieces_10]] - `defines` [EXTRACTED]
- [[plain()_1]] - `references` [EXTRACTED]
- [[read_ends()]] - `references` [EXTRACTED]
- [[seam_2]] - `defines` [EXTRACTED]
- [[st_2]] - `defines` [EXTRACTED]
- [[travel()]] - `references` [EXTRACTED]
- [[uint32_t_82]] - `references` [EXTRACTED]
- [[uint8_t_10]] - `references` [EXTRACTED]
- [[uses_4]] - `defines` [EXTRACTED]
- [[v0_6]] - `defines` [EXTRACTED]
- [[v1_6]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_91