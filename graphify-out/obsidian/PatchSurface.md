---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 116"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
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
- [[dot-size()_2]] - `method` [EXTRACTED]
- [[dot-surface()_5]] - `references` [EXTRACTED]
- [[Control]] - `references` [EXTRACTED]
- [[PatchExport]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[PatchFacebuild()]] - `references` [EXTRACTED]
- [[PatchTracer]] - `references` [EXTRACTED]
- [[brute()]] - `references` [EXTRACTED]
- [[curvature()_1]] - `references` [EXTRACTED]
- [[du]] - `defines` [EXTRACTED]
- [[dv]] - `defines` [EXTRACTED]
- [[error_1]] - `defines` [EXTRACTED]
- [[from_extrusion()]] - `references` [EXTRACTED]
- [[from_revolution()]] - `references` [EXTRACTED]
- [[from_spline()]] - `references` [EXTRACTED]
- [[ku]] - `defines` [EXTRACTED]
- [[kv]] - `defines` [EXTRACTED]
- [[open_2]] - `defines` [EXTRACTED]
- [[patch.h]] - `contains` [EXTRACTED]
- [[patches_of()]] - `references` [EXTRACTED]
- [[point_at()]] - `references` [EXTRACTED]
- [[points_3]] - `defines` [EXTRACTED]
- [[rational]] - `defines` [EXTRACTED]
- [[turned()_3]] - `references` [EXTRACTED]
- [[uint8_t_1]] - `references` [EXTRACTED]
- [[vector_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116