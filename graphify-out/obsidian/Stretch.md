---
source_file: "include/fieldgeom/brep/kernel.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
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
- [[dot-normal_of()]] - `references` [EXTRACTED]
- [[Case_3]] - `references` [EXTRACTED]
- [[CurveKind]] - `references` [EXTRACTED]
- [[Dir2]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[Sweep]] - `references` [EXTRACTED]
- [[Turn]] - `references` [EXTRACTED]
- [[a]] - `defines` [EXTRACTED]
- [[add_ellipse()]] - `references` [EXTRACTED]
- [[arc_between()]] - `references` [EXTRACTED]
- [[at()_2]] - `references` [EXTRACTED]
- [[b]] - `defines` [EXTRACTED]
- [[box_of()]] - `references` [EXTRACTED]
- [[brute_nearest()_1]] - `references` [EXTRACTED]
- [[d0]] - `defines` [EXTRACTED]
- [[d1]] - `defines` [EXTRACTED]
- [[end_of()]] - `references` [EXTRACTED]
- [[ends_of()]] - `references` [EXTRACTED]
- [[frame]] - `defines` [EXTRACTED]
- [[grows_at()]] - `references` [EXTRACTED]
- [[kernel.h]] - `contains` [EXTRACTED]
- [[kind_4]] - `defines` [EXTRACTED]
- [[make_stretch()]] - `references` [EXTRACTED]
- [[make_stretch()_1]] - `references` [EXTRACTED]
- [[nearest_on()]] - `references` [EXTRACTED]
- [[nearest_on_circle()]] - `references` [EXTRACTED]
- [[nearest_on_ellipse()]] - `references` [EXTRACTED]
- [[nearest_on_line()]] - `references` [EXTRACTED]
- [[on_stretch()]] - `references` [EXTRACTED]
- [[point_at()]] - `references` [EXTRACTED]
- [[start_of()]] - `references` [EXTRACTED]
- [[stretch_box()]] - `references` [EXTRACTED]
- [[sweep_2]] - `defines` [EXTRACTED]
- [[t0]] - `defines` [EXTRACTED]
- [[t1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan