---
source_file: "include/fieldgeom/brep/kernel.h"
type: "code"
community: "Community 322"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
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
- [[Case_4]] - `references` [EXTRACTED]
- [[CurveKind]] - `references` [EXTRACTED]
- [[Dir2]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[Sweep]] - `references` [EXTRACTED]
- [[Turn]] - `references` [EXTRACTED]
- [[a_8]] - `defines` [EXTRACTED]
- [[add_ellipse()]] - `references` [EXTRACTED]
- [[arc_between()]] - `references` [EXTRACTED]
- [[at()_3]] - `references` [EXTRACTED]
- [[b_7]] - `defines` [EXTRACTED]
- [[box_of()_2]] - `references` [EXTRACTED]
- [[brute_nearest()_1]] - `references` [EXTRACTED]
- [[d0]] - `defines` [EXTRACTED]
- [[d1_1]] - `defines` [EXTRACTED]
- [[end_of()_1]] - `references` [EXTRACTED]
- [[ends_of()]] - `references` [EXTRACTED]
- [[frame_6]] - `defines` [EXTRACTED]
- [[grows_at()]] - `references` [EXTRACTED]
- [[kernel.h]] - `contains` [EXTRACTED]
- [[kind_32]] - `defines` [EXTRACTED]
- [[make_stretch()_1]] - `references` [EXTRACTED]
- [[make_stretch()]] - `references` [EXTRACTED]
- [[nearest_on()_1]] - `references` [EXTRACTED]
- [[nearest_on_circle()]] - `references` [EXTRACTED]
- [[nearest_on_ellipse()]] - `references` [EXTRACTED]
- [[nearest_on_line()]] - `references` [EXTRACTED]
- [[on_stretch()]] - `references` [EXTRACTED]
- [[point_at()_2]] - `references` [EXTRACTED]
- [[start_of()]] - `references` [EXTRACTED]
- [[stretch_box()]] - `references` [EXTRACTED]
- [[sweep_3]] - `defines` [EXTRACTED]
- [[t0_5]] - `defines` [EXTRACTED]
- [[t1_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322