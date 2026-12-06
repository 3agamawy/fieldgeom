---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 97"
location: "L91"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_97
---

# Curve

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Curve` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:91](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:91)

```cpp
struct Curve {
  CurveKind kind = CurveKind::Unsupported;
  Frame3 frame;
  // Circle: {r}. Ellipse: {a, b}. Hyperbola: {a, b}. Parabola: {f}.
  std::array<double, 2> params{};
  // BSpline: index into Model::splines, or kNoIndex when its data could not be read.
  std::uint32_t spline = kNoIndex;
  SourceRef source;
};
```
<!-- context:end -->

## Connections
- [[CurveKind]] - `references` [EXTRACTED]
- [[Found]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[Ring]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[array_4]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[conic_polyline()]] - `references` [EXTRACTED]
- [[frame_6]] - `defines` [EXTRACTED]
- [[kind_16]] - `defines` [EXTRACTED]
- [[one_edge()]] - `references` [EXTRACTED]
- [[parameter_of()_1]] - `references` [EXTRACTED]
- [[params_2]] - `defines` [EXTRACTED]
- [[point_at()_3]] - `references` [EXTRACTED]
- [[source_10]] - `defines` [EXTRACTED]
- [[spline_1]] - `defines` [EXTRACTED]
- [[uint32_t_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_97