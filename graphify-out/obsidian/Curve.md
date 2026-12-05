---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "B-rep Model Geometry"
location: "L69"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Model_Geometry
---

# Curve

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Curve` · in [[model.h]] · [include/fieldgeom/brep/model.h:69](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:69)

```cpp
struct Curve {
  CurveKind kind = CurveKind::Unsupported;
  Frame3 frame;
  // Circle: {r}. Ellipse: {a, b}.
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
- [[array]] - `references` [EXTRACTED]
- [[frame]] - `defines` [EXTRACTED]
- [[kind]] - `defines` [EXTRACTED]
- [[model.h]] - `contains` [EXTRACTED]
- [[one_edge()]] - `references` [EXTRACTED]
- [[parameter_of()_1]] - `references` [EXTRACTED]
- [[params]] - `defines` [EXTRACTED]
- [[point_at()_1]] - `references` [EXTRACTED]
- [[source_7]] - `defines` [EXTRACTED]
- [[spline]] - `defines` [EXTRACTED]
- [[uint32_t_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Model_Geometry