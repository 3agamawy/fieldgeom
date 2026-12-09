---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 61"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_61
---

# SolidCheck

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::SolidCheck` · in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:53](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:53)

```cpp
struct SolidCheck {
  std::vector<ShellCheck> shells;  // in the order of Solid::shells
  // The largest gap found, in millimetres: between a vertex and the end of an edge's curve, and
  // between an edge's curve and the surfaces of the faces that use it. The second is sampled at
  // 17 points along each edge, and on a B-spline curve at 16 more for each further stretch
  // between two knots, so it is a lower bound of the true gap.
  double measured_tolerance = 0.0;
  // Uses of an edge that could not be measured: its surface is not an exact kind, or its curve
  // is neither a conic nor a B-spline curve with its data.
  std::uint32_t unmeasured = 0;
  std::uint32_t faces_by_kind[kSurfaceKindCount] = {};
  std::uint32_t edges_by_kind[kCurveKindCount] = {};
};
```
<!-- context:end -->

## Connections
- [[ModelCheck]] - `references` [EXTRACTED]
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - `implements` [INFERRED]
- [[ShellCheck]] - `references` [EXTRACTED]
- [[brepcheck.h]] - `contains` [EXTRACTED]
- [[closed()]] - `references` [EXTRACTED]
- [[edges_by_kind_1]] - `defines` [EXTRACTED]
- [[faces_by_kind_1]] - `defines` [EXTRACTED]
- [[measured_tolerance_2]] - `defines` [EXTRACTED]
- [[shells_3]] - `defines` [EXTRACTED]
- [[uint32_t_74]] - `references` [EXTRACTED]
- [[unmeasured_1]] - `defines` [EXTRACTED]
- [[vector_103]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_61