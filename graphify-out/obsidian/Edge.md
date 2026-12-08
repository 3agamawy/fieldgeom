---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 230"
location: "L123"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_230
---

# Edge

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Edge` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:123](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:123)

```cpp
// An edge runs from v0 to v1. On its curve it runs from parameter t0 to t1: upwards when
// `same_sense` is true and downwards otherwise. A closed edge has v0 == v1 and covers one whole
// period. On a B-spline curve with data, t0 and t1 are the parameters nearest to the two
// vertices, and an edge that passes the point where a closed curve starts has t1 on the far side
// of t0. On a hyperbola and a parabola t0 < t1 exactly when `same_sense` is true. For other
// curves, t0 and t1 are 0.
struct Edge {
  std::uint32_t curve = kNoIndex;
  std::uint32_t v0 = kNoIndex;
  std::uint32_t v1 = kNoIndex;
  double t0 = 0.0;
  double t1 = 0.0;
  bool same_sense = true;
  SourceRef source;
};
```
<!-- context:end -->

## Connections
- [[dot-edge()_2]] - `references` [EXTRACTED]
- [[Found]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[Readerset_range()]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[conic_polyline()]] - `references` [EXTRACTED]
- [[curve_4]] - `defines` [EXTRACTED]
- [[edge_box()]] - `references` [EXTRACTED]
- [[edge_polyline()]] - `references` [EXTRACTED]
- [[edge_text()]] - `references` [EXTRACTED]
- [[make_stretch()_1]] - `references` [EXTRACTED]
- [[pieces_of()]] - `references` [EXTRACTED]
- [[point_on()]] - `references` [EXTRACTED]
- [[read_spline()]] - `references` [EXTRACTED]
- [[same_sense_2]] - `defines` [EXTRACTED]
- [[source_9]] - `defines` [EXTRACTED]
- [[spline_polyline()]] - `references` [EXTRACTED]
- [[steps_along()]] - `references` [EXTRACTED]
- [[t0_2]] - `defines` [EXTRACTED]
- [[t1_2]] - `defines` [EXTRACTED]
- [[uint32_t_29]] - `references` [EXTRACTED]
- [[v0_3]] - `defines` [EXTRACTED]
- [[v1_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_230