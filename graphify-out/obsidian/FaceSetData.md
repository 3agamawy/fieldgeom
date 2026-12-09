---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 122"
location: "L152"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# FaceSet::Data

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::Data` · in [[face_set_data.h]] · [src/brep/face_set_data.h:152](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:152)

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
- [[curves_1]] - `defines` [EXTRACTED]
- [[edges_2]] - `defines` [EXTRACTED]
- [[exact_2]] - `defines` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[faces_3]] - `defines` [EXTRACTED]
- [[flip]] - `defines` [EXTRACTED]
- [[info]] - `defines` [EXTRACTED]
- [[nodes_1]] - `defines` [EXTRACTED]
- [[of_model]] - `defines` [EXTRACTED]
- [[order_1]] - `defines` [EXTRACTED]
- [[reach_1]] - `defines` [EXTRACTED]
- [[slack]] - `defines` [EXTRACTED]
- [[uint32_t_10]] - `references` [EXTRACTED]
- [[vector_12]] - `references` [EXTRACTED]
- [[vertices_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122