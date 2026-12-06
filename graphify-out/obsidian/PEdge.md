---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Assembly Reader"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# PEdge

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PEdge` · in [[face_set_data.h]] · [src/brep/face_set_data.h:51](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:51)

```cpp
struct PEdge {
  Stretch st;  // of a line, a circle or an ellipse
  // An edge on a B-spline curve, a hyperbola or a parabola: its pieces in Data::curves. Then
  // `st` says nothing.
  std::uint32_t pieces = kNoIndex;
  std::uint32_t v0 = kNoIndex;                   // the vertex where the stretch starts
  std::uint32_t v1 = kNoIndex;                   // and where it ends
  std::uint32_t face[2] = {kNoIndex, kNoIndex};  // the faces that use it
  std::uint8_t uses = 0;
  bool seam = false;  // used twice by one face: it lies inside that face and bounds nothing
};
```
<!-- context:end -->

## Connections
- [[FaceSetData]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[cross_edge()]] - `references` [EXTRACTED]
- [[cross_pieces()]] - `references` [EXTRACTED]
- [[edge_sign()]] - `references` [EXTRACTED]
- [[face_11]] - `defines` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[middle_of()]] - `references` [EXTRACTED]
- [[nearest_on()_1]] - `references` [EXTRACTED]
- [[pieces_1]] - `defines` [EXTRACTED]
- [[read_ends()]] - `references` [EXTRACTED]
- [[seam]] - `defines` [EXTRACTED]
- [[st]] - `defines` [EXTRACTED]
- [[travel()]] - `references` [EXTRACTED]
- [[uint32_t_18]] - `references` [EXTRACTED]
- [[uint8_t_3]] - `references` [EXTRACTED]
- [[uses]] - `defines` [EXTRACTED]
- [[v0_1]] - `defines` [EXTRACTED]
- [[v1_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader