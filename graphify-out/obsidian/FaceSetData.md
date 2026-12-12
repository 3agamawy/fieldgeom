---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 91"
location: "L157"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_91
---

# FaceSet::Data

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::Data` · in [[face_set_data.h]] · [src/brep/face_set_data.h:157](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:157)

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
  // The faces with a gap, largest first (docs/specs/P2.md, section 14). Decisions still use
  // `slack`; a stated bound adds only the gaps of the faces that could be the nearest.
  struct Loose {
    double gap;          // in mm, at most info.tolerance
    Box3 box;            // holds the face, or everything when it has no box
    std::uint32_t face;  // index into `faces`
  };
  std::vector<Loose> loose;
};
```
<!-- context:end -->

## Connections
- [[FaceSetInfo]] - `references` [EXTRACTED]
- [[Loose]] - `defines` [EXTRACTED]
- [[Node_1]] - `references` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[PVertex]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[boxes_1]] - `defines` [EXTRACTED]
- [[curves_4]] - `defines` [EXTRACTED]
- [[edges_11]] - `defines` [EXTRACTED]
- [[exact_12]] - `defines` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[faces_23]] - `defines` [EXTRACTED]
- [[flip_1]] - `defines` [EXTRACTED]
- [[info_2]] - `defines` [EXTRACTED]
- [[nodes_8]] - `defines` [EXTRACTED]
- [[of_model]] - `defines` [EXTRACTED]
- [[order_1]] - `defines` [EXTRACTED]
- [[reach_13]] - `defines` [EXTRACTED]
- [[slack_7]] - `defines` [EXTRACTED]
- [[uint32_t_113]] - `references` [EXTRACTED]
- [[vector_13]] - `references` [EXTRACTED]
- [[vertices_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_91