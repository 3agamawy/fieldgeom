---
source_file: "include/fieldgeom/brep/bezier.h"
type: "code"
community: "Community 6"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# PieceCurve

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PieceCurve` · in [[bezier.h]] · [include/fieldgeom/brep/bezier.h:33](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bezier.h:33)

```cpp
// A stretch of a curve as pieces joined end to end, in the direction the parameter grows.
struct PieceCurve {
  std::vector<IVec3> xyz;   // the control points, each multiplied by its weight
  std::vector<Interval> w;  // the weights, all positive
  std::vector<Piece> pieces;
  Box3 box;  // contains all of it
};
```
<!-- context:end -->

## Connections
- [[dot-Undo()_2]] - `references` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[FaceSetData]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Piece]] - `references` [EXTRACTED]
- [[Ref]] - `references` [EXTRACTED]
- [[Undo]] - `references` [EXTRACTED]
- [[add_box()]] - `references` [EXTRACTED]
- [[add_conic()]] - `references` [EXTRACTED]
- [[add_ellipse()]] - `references` [EXTRACTED]
- [[add_hyperbola()]] - `references` [EXTRACTED]
- [[add_parabola()]] - `references` [EXTRACTED]
- [[add_spline()]] - `references` [EXTRACTED]
- [[append()]] - `references` [EXTRACTED]
- [[bezier.h]] - `contains` [EXTRACTED]
- [[box_17]] - `defines` [EXTRACTED]
- [[crossings()_2]] - `references` [EXTRACTED]
- [[edge_box()]] - `references` [EXTRACTED]
- [[end_of()_2]] - `references` [EXTRACTED]
- [[nearest_on()_1]] - `references` [EXTRACTED]
- [[pieces_11]] - `defines` [EXTRACTED]
- [[pieces_of()]] - `references` [EXTRACTED]
- [[point_at()_4]] - `references` [EXTRACTED]
- [[short_arc()]] - `references` [EXTRACTED]
- [[start_of()_1]] - `references` [EXTRACTED]
- [[travel_at()]] - `references` [EXTRACTED]
- [[vector_150]] - `references` [EXTRACTED]
- [[w_4]] - `defines` [EXTRACTED]
- [[way_at()]] - `references` [EXTRACTED]
- [[xyz]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6