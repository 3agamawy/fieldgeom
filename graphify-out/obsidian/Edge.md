---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 30"
location: "L104"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_30
---

# Edge

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Edge` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:104](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:104)

```cpp
// An edge runs from v0 to v1. On its curve it runs from parameter t0 to t1: upwards when
// `same_sense` is true and downwards otherwise. A closed edge has v0 == v1 and covers one whole
// period. On a B-spline curve with data, t0 and t1 are the parameters nearest to the two
// vertices, and an edge that passes the point where a closed curve starts has t1 on the far side
// of t0. For other curves that are not exact, t0 and t1 are 0.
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
- [[Found]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[Readerset_range()]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[curve_2]] - `defines` [EXTRACTED]
- [[edge_box()]] - `references` [EXTRACTED]
- [[edge_polyline()]] - `references` [EXTRACTED]
- [[make_stretch()]] - `references` [EXTRACTED]
- [[same_sense_1]] - `defines` [EXTRACTED]
- [[source_4]] - `defines` [EXTRACTED]
- [[spline_polyline()]] - `references` [EXTRACTED]
- [[t0_4]] - `defines` [EXTRACTED]
- [[t1_3]] - `defines` [EXTRACTED]
- [[uint32_t_25]] - `references` [EXTRACTED]
- [[v0_2]] - `defines` [EXTRACTED]
- [[v1_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_30