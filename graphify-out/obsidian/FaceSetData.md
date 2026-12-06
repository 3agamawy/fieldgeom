---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Assembly Reader"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# FaceSet::Data

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::Data` · in [[face_set_data.h]] · [src/brep/face_set_data.h:101](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:101)

```cpp
struct FaceSet::Data {
  FaceSetInfo info;
  std::vector<PVertex> vertices;
  std::vector<PEdge> edges;
  std::vector<PieceCurve> curves;       // the edges that are no line, circle or ellipse
  std::vector<PFace> faces;             // in the order of the solid's shells
  std::vector<std::uint32_t> of_model;  // Model::faces index -> faces index, or kNoIndex
  std::vector<std::uint32_t> exact;     // the faces that are evaluated
  std::vector<std::uint32_t> boxes;     // the faces that are not, with a box
  std::vector<Node> nodes;              // the hierarchy over `exact`. nodes[0] is the root
  std::vector<std::uint32_t> order;
  double flip = 1.0;   // -1: the solid is written inside out
  double slack = 0.0;  // added to both ends of every distance: tolerance and frame rounding
  double reach = 0.0;  // the largest coordinate of the solid, for that rounding
};
```
<!-- context:end -->

## Connections
- [[FaceSetInfo]] - `references` [EXTRACTED]
- [[Node_1]] - `references` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[PVertex]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[boxes]] - `defines` [EXTRACTED]
- [[curves_2]] - `defines` [EXTRACTED]
- [[edges_4]] - `defines` [EXTRACTED]
- [[exact_3]] - `defines` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[faces_8]] - `defines` [EXTRACTED]
- [[flip]] - `defines` [EXTRACTED]
- [[info_2]] - `defines` [EXTRACTED]
- [[nodes]] - `defines` [EXTRACTED]
- [[of_model]] - `defines` [EXTRACTED]
- [[order]] - `defines` [EXTRACTED]
- [[reach_2]] - `defines` [EXTRACTED]
- [[slack]] - `defines` [EXTRACTED]
- [[uint32_t_18]] - `references` [EXTRACTED]
- [[vector_35]] - `references` [EXTRACTED]
- [[vertices_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader