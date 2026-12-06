---
source_file: "include/fieldgeom/brep/kernel.h"
type: "code"
community: "Product Readiness and Identity"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Stretch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Stretch` · in [[kernel.h]] · [include/fieldgeom/brep/kernel.h:37](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/kernel.h:37)

```cpp
// The stretch of a curve that an edge covers, always in the direction of increasing parameter
// (for a circle or an ellipse: counter-clockwise seen from the tip of the frame's z).
struct Stretch {
  CurveKind kind = CurveKind::Line;  // Line, Circle or Ellipse
  Frame3 frame;                      // line: origin + t * x
  double a = 0.0;                    // circle: the radius. Ellipse: the half axis along x
  double b = 0.0;                    // circle: the radius. Ellipse: the half axis along y
  double t0 = 0.0;                   // line: where the stretch starts, in mm along x
  double t1 = 0.0;                   // line: where it ends, t0 < t1
  Dir2 d0;                           // circle, ellipse: where the stretch starts
  Dir2 d1;                           // circle, ellipse: where it ends
  Sweep sweep = Sweep::Full;
};
```
<!-- context:end -->

## Connections
- [[Case_2]] - `references` [EXTRACTED]
- [[CurveKind]] - `references` [EXTRACTED]
- [[Dir2]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[Sweep]] - `references` [EXTRACTED]
- [[a]] - `defines` [EXTRACTED]
- [[arc_between()]] - `references` [EXTRACTED]
- [[at()_1]] - `references` [EXTRACTED]
- [[b]] - `defines` [EXTRACTED]
- [[box_of()_1]] - `references` [EXTRACTED]
- [[brute_nearest()]] - `references` [EXTRACTED]
- [[d0]] - `defines` [EXTRACTED]
- [[d1]] - `defines` [EXTRACTED]
- [[end_of()]] - `references` [EXTRACTED]
- [[ends_of()]] - `references` [EXTRACTED]
- [[frame_1]] - `defines` [EXTRACTED]
- [[kernel.h]] - `contains` [EXTRACTED]
- [[kind_5]] - `defines` [EXTRACTED]
- [[make_stretch()]] - `references` [EXTRACTED]
- [[make_stretch()_1]] - `references` [EXTRACTED]
- [[nearest_on()]] - `references` [EXTRACTED]
- [[nearest_on_circle()]] - `references` [EXTRACTED]
- [[nearest_on_ellipse()]] - `references` [EXTRACTED]
- [[nearest_on_line()]] - `references` [EXTRACTED]
- [[on_stretch()]] - `references` [EXTRACTED]
- [[point_at()]] - `references` [EXTRACTED]
- [[start_of()]] - `references` [EXTRACTED]
- [[sweep_1]] - `defines` [EXTRACTED]
- [[t0_1]] - `defines` [EXTRACTED]
- [[t1_1]] - `defines` [EXTRACTED]
- [[travel()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity