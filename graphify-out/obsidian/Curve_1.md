---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 274"
location: "L112"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_274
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
- [[Frame3]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[array_10]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[frame_4]] - `defines` [EXTRACTED]
- [[kind_16]] - `defines` [EXTRACTED]
- [[params_2]] - `defines` [EXTRACTED]
- [[source_9]] - `defines` [EXTRACTED]
- [[spline]] - `defines` [EXTRACTED]
- [[uint32_t_42]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_274