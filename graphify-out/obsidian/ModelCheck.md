---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 240"
location: "L82"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# ModelCheck

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::ModelCheck` · in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:82](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:82)

```cpp
struct ModelCheck {
  std::vector<SolidCheck> solids;  // in the order of Model::solids
  // Per Model::edges: the largest gap measured along the edge, between its curve and the surfaces
  // of the faces that use it, and between the ends of its curve and its vertices. Infinite when a
  // use of it could not be measured. 0 for an edge no checked solid uses.
  std::vector<double> edge_gap;
  // Per Model::vertices: the largest gap between the vertex and the ends of the curves of its
  // edges, or the surface of a face it is alone on. Infinite when one of them could not be
  // measured.
  std::vector<double> vertex_gap;
  double measured_tolerance = 0.0;
  bool has_extent = false;  // false: the model has no vertex
  Vec3 extent_min;          // the box of the vertices. Curved faces can reach beyond it
  Vec3 extent_max;
};
```
<!-- context:end -->

## Connections
- [[FaceSetbuild()]] - `references` [EXTRACTED]
- [[FaceSetbuild_with()]] - `references` [EXTRACTED]
- [[Part]] - `references` [EXTRACTED]
- [[SolidCheck]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brepcheck.h]] - `contains` [EXTRACTED]
- [[check()]] - `references` [EXTRACTED]
- [[edge_gap]] - `defines` [EXTRACTED]
- [[extent_max]] - `defines` [EXTRACTED]
- [[extent_min]] - `defines` [EXTRACTED]
- [[face_gap()]] - `references` [EXTRACTED]
- [[has_extent]] - `defines` [EXTRACTED]
- [[measured_tolerance_1]] - `defines` [EXTRACTED]
- [[solids_6]] - `defines` [EXTRACTED]
- [[vector_103]] - `references` [EXTRACTED]
- [[vertex_gap]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240