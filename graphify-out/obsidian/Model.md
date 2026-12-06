---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Exchange-File Records"
location: "L150"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Model` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:150](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:150)

```cpp
// One part.
struct Model {
  std::vector<Surface> surfaces;
  std::vector<Curve> curves;
  std::vector<BSplineCurve> splines;
  std::vector<Vertex> vertices;
  std::vector<Edge> edges;
  std::vector<Face> faces;
  std::vector<Solid> solids;
};
```
<!-- context:end -->

## Connections
- [[dot-Dump()]] - `references` [EXTRACTED]
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[Builder]] - `references` [EXTRACTED]
- [[Curve]] - `references` [EXTRACTED]
- [[Dump]] - `references` [EXTRACTED]
- [[Edge]] - `references` [EXTRACTED]
- [[Face]] - `references` [EXTRACTED]
- [[FaceSetbuild()]] - `references` [EXTRACTED]
- [[Found]] - `references` [EXTRACTED]
- [[Loaded]] - `references` [EXTRACTED]
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - `implements` [EXTRACTED]
- [[P1.1 core additions, B-rep data model, byte sources]] - `implements` [INFERRED]
- [[Part]] - `references` [EXTRACTED]
- [[S7 the STEP reader produces neutral B-rep data (fgbrep) and knows nothing about fields]] - `rationale_for` [INFERRED]
- [[Solid_1]] - `references` [EXTRACTED]
- [[Solid]] - `references` [EXTRACTED]
- [[Surface]] - `references` [EXTRACTED]
- [[Vertex]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[check()_2]] - `references` [EXTRACTED]
- [[check_shell()]] - `references` [EXTRACTED]
- [[curves_1]] - `defines` [EXTRACTED]
- [[edge_box()]] - `references` [EXTRACTED]
- [[edge_polyline()]] - `references` [EXTRACTED]
- [[edges_5]] - `defines` [EXTRACTED]
- [[expect_honest()]] - `references` [EXTRACTED]
- [[extent_of()]] - `references` [EXTRACTED]
- [[face_box()]] - `references` [EXTRACTED]
- [[face_cloud()]] - `references` [EXTRACTED]
- [[faces_8]] - `defines` [EXTRACTED]
- [[holds_apex()]] - `references` [EXTRACTED]
- [[is_exact()]] - `references` [EXTRACTED]
- [[loop_points()]] - `references` [EXTRACTED]
- [[make_stretch()_1]] - `references` [EXTRACTED]
- [[one_edge()]] - `references` [EXTRACTED]
- [[one_spline_edge()]] - `references` [EXTRACTED]
- [[planar_area()]] - `references` [EXTRACTED]
- [[reach_of()]] - `references` [EXTRACTED]
- [[refit_edges()]] - `references` [EXTRACTED]
- [[same_cycle()]] - `references` [EXTRACTED]
- [[solid_points()]] - `references` [EXTRACTED]
- [[solids_5]] - `defines` [EXTRACTED]
- [[splines]] - `defines` [EXTRACTED]
- [[surfaces_1]] - `defines` [EXTRACTED]
- [[to_boundary()]] - `references` [EXTRACTED]
- [[valid()]] - `references` [EXTRACTED]
- [[vector_1]] - `references` [EXTRACTED]
- [[vertices_3]] - `defines` [EXTRACTED]
- [[winding()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records