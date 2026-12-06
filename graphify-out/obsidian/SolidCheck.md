---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Model Check Results"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Model_Check_Results
---

# SolidCheck

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::SolidCheck` · in [[check.h]] · [include/fieldgeom/brep/check.h:44](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:44)

```cpp
struct SolidCheck {
  std::vector<ShellCheck> shells;  // in the order of Solid::shells
  // The largest gap found, in millimetres: between a vertex and the end of an edge's curve, and
  // between an edge's curve and the surfaces of the faces that use it. The second is sampled at
  // 17 points along each edge, so it is a lower bound of the true gap.
  double measured_tolerance = 0.0;
  std::uint32_t unmeasured = 0;  // uses of an edge whose curve or surface is not an exact kind
  std::uint32_t faces_by_kind[kSurfaceKindCount] = {};
  std::uint32_t edges_by_kind[kCurveKindCount] = {};
};
```
<!-- context:end -->

## Connections
- [[ModelCheck]] - `references` [EXTRACTED]
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - `implements` [INFERRED]
- [[ShellCheck]] - `references` [EXTRACTED]
- [[check.h]] - `contains` [EXTRACTED]
- [[closed()]] - `references` [EXTRACTED]
- [[edges_by_kind]] - `defines` [EXTRACTED]
- [[faces_by_kind]] - `defines` [EXTRACTED]
- [[measured_tolerance_1]] - `defines` [EXTRACTED]
- [[shells_2]] - `defines` [EXTRACTED]
- [[uint32_t_12]] - `references` [EXTRACTED]
- [[unmeasured]] - `defines` [EXTRACTED]
- [[vector_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Model_Check_Results