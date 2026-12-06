---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 62"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_62
---

# Curve

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Curve` · in [[model.h]] · [include/fieldgeom/brep/model.h:75](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:75)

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
- [[array_3]] - `references` [EXTRACTED]
- [[frame_4]] - `defines` [EXTRACTED]
- [[kind_9]] - `defines` [EXTRACTED]
- [[model.h]] - `contains` [EXTRACTED]
- [[one_edge()]] - `references` [EXTRACTED]
- [[parameter_of()]] - `references` [EXTRACTED]
- [[params_3]] - `defines` [EXTRACTED]
- [[point_at()_1]] - `references` [EXTRACTED]
- [[source_11]] - `defines` [EXTRACTED]
- [[spline_1]] - `defines` [EXTRACTED]
- [[uint32_t_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_62