---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 21"
location: "L169"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_21
---

# Model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Model` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:169](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:169)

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
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - `implements` [EXTRACTED]
- [[P1.1 core additions, B-rep data model, byte sources]] - `implements` [INFERRED]
- [[Part]] - `references` [EXTRACTED]
- [[S7 the STEP reader produces neutral B-rep data (fgbrep) and knows nothing about fields]] - `rationale_for` [INFERRED]
- [[Solid_1]] - `references` [EXTRACTED]
- [[Solid]] - `references` [EXTRACTED]
- [[Surface]] - `references` [EXTRACTED]
- [[Vertex]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[curves_1]] - `defines` [EXTRACTED]
- [[edges_3]] - `defines` [EXTRACTED]
- [[faces_6]] - `defines` [EXTRACTED]
- [[solids_3]] - `defines` [EXTRACTED]
- [[splines]] - `defines` [EXTRACTED]
- [[surfaces_1]] - `defines` [EXTRACTED]
- [[vector_33]] - `references` [EXTRACTED]
- [[vertices_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_21