---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "B-rep Model Geometry"
location: "L144"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Model_Geometry
---

# Model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Model` · in [[model.h]] · [include/fieldgeom/brep/model.h:144](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:144)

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
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[Curve]] - `references` [EXTRACTED]
- [[Edge]] - `references` [EXTRACTED]
- [[Face]] - `references` [EXTRACTED]
- [[Found]] - `references` [EXTRACTED]
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - `implements` [EXTRACTED]
- [[P1.1 core additions, B-rep data model, byte sources]] - `implements` [INFERRED]
- [[Part]] - `references` [EXTRACTED]
- [[S7 the STEP reader produces neutral B-rep data (fgbrep) and knows nothing about fields]] - `rationale_for` [INFERRED]
- [[Solid]] - `references` [EXTRACTED]
- [[Surface]] - `references` [EXTRACTED]
- [[Vertex]] - `references` [EXTRACTED]
- [[check()]] - `references` [EXTRACTED]
- [[check_shell()]] - `references` [EXTRACTED]
- [[curves]] - `defines` [EXTRACTED]
- [[edge_polyline()]] - `references` [EXTRACTED]
- [[edges_1]] - `defines` [EXTRACTED]
- [[extent_of()]] - `references` [EXTRACTED]
- [[faces_2]] - `defines` [EXTRACTED]
- [[is_exact()_1]] - `references` [EXTRACTED]
- [[model.h]] - `contains` [EXTRACTED]
- [[one_edge()]] - `references` [EXTRACTED]
- [[one_spline_edge()]] - `references` [EXTRACTED]
- [[planar_area()]] - `references` [EXTRACTED]
- [[reach_of()]] - `references` [EXTRACTED]
- [[same_cycle()]] - `references` [EXTRACTED]
- [[solids_2]] - `defines` [EXTRACTED]
- [[splines]] - `defines` [EXTRACTED]
- [[surfaces]] - `defines` [EXTRACTED]
- [[valid()]] - `references` [EXTRACTED]
- [[vector_3]] - `references` [EXTRACTED]
- [[vertices_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Model_Geometry