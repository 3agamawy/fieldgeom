---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 56"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# PatchSurface

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchSurface` · in [[patch.h]] · [include/fieldgeom/brep/patch.h:43](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:43)

```cpp
// A whole surface as a grid of patches. Patch (i, j) covers [ku[i], ku[i+1]] x [kv[j], kv[j+1]].
struct PatchSurface {
  int du = 1;  // the degree in u, and in v
  int dv = 1;
  bool rational = false;  // false: every weight is exactly 1
  std::vector<double> ku;
  std::vector<double> kv;
  std::vector<Control> points;  // patch by patch, each one row after row: [a * (dv + 1) + b]
  // Ends that are only there because a surface without an end was cut off: at the first and last u
  // and v, as bits 0 to 3. A face that reaches one of them is not bounded.
  std::uint8_t open = 0;
  // Every point of the surface is within this of the exact one.
  double error = 0.0;

  int size() const { return (du + 1) * (dv + 1); }
  std::size_t patches() const { return (ku.size() - 1) * (kv.size() - 1); }
};
```
<!-- context:end -->

## Connections
- [[dot-fit()]] - `references` [EXTRACTED]
- [[dot-patches()]] - `method` [EXTRACTED]
- [[dot-size()_1]] - `method` [EXTRACTED]
- [[dot-surface()_5]] - `references` [EXTRACTED]
- [[Control]] - `references` [EXTRACTED]
- [[PatchExport]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[PatchFacebuild()]] - `references` [EXTRACTED]
- [[PatchTracer]] - `references` [EXTRACTED]
- [[brute()]] - `references` [EXTRACTED]
- [[du]] - `defines` [EXTRACTED]
- [[dv]] - `defines` [EXTRACTED]
- [[error_7]] - `defines` [EXTRACTED]
- [[from_extrusion()]] - `references` [EXTRACTED]
- [[from_revolution()]] - `references` [EXTRACTED]
- [[from_spline()]] - `references` [EXTRACTED]
- [[ku]] - `defines` [EXTRACTED]
- [[kv]] - `defines` [EXTRACTED]
- [[open_7]] - `defines` [EXTRACTED]
- [[patch.h]] - `contains` [EXTRACTED]
- [[patches_of()_1]] - `references` [EXTRACTED]
- [[point_at()_2]] - `references` [EXTRACTED]
- [[points_19]] - `defines` [EXTRACTED]
- [[rational_1]] - `defines` [EXTRACTED]
- [[uint8_t_6]] - `references` [EXTRACTED]
- [[vector_101]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56