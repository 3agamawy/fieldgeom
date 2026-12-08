---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 21"
location: "L112"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_21
---

# Curve

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Curve` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:112](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:112)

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
- [[Found_1]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[Ring]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[array_7]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[conic_polyline()]] - `references` [EXTRACTED]
- [[frame_3]] - `defines` [EXTRACTED]
- [[kind_12]] - `defines` [EXTRACTED]
- [[one_edge()]] - `references` [EXTRACTED]
- [[params_1]] - `defines` [EXTRACTED]
- [[read_spline()]] - `references` [EXTRACTED]
- [[source_5]] - `defines` [EXTRACTED]
- [[spline]] - `defines` [EXTRACTED]
- [[uint32_t_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_21