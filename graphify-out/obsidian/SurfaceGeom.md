---
source_file: "include/fieldgeom/brep/kernel.h"
type: "code"
community: "Community 287"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_287
---

# SurfaceGeom

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::SurfaceGeom` · in [[kernel.h]] · [include/fieldgeom/brep/kernel.h:79](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/kernel.h:79)

```cpp
// One of the five exact surfaces, prepared.
struct SurfaceGeom {
  SurfaceKind kind = SurfaceKind::Plane;
  Frame3 frame;
  double r = 0.0;  // sphere, cylinder: the radius. Cone: the radius at the origin. Torus: the tube
  double big = 0.0;  // torus: the radius of the tube's centre circle
  double k = 0.0;    // cone: the tangent of the half angle. The radius at height v is r + k v
};
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[SurfaceKind]] - `references` [EXTRACTED]
- [[apex_side()]] - `references` [EXTRACTED]
- [[bend()]] - `references` [EXTRACTED]
- [[big_2]] - `defines` [EXTRACTED]
- [[box_of()]] - `references` [EXTRACTED]
- [[cone_distance()]] - `references` [EXTRACTED]
- [[expect_foot()]] - `references` [EXTRACTED]
- [[face_box()]] - `references` [EXTRACTED]
- [[foot()_1]] - `references` [EXTRACTED]
- [[frame_4]] - `defines` [EXTRACTED]
- [[implicit()]] - `references` [EXTRACTED]
- [[k_3]] - `defines` [EXTRACTED]
- [[kernel.h]] - `contains` [EXTRACTED]
- [[kind_19]] - `defines` [EXTRACTED]
- [[normal_at()]] - `references` [EXTRACTED]
- [[prepare()]] - `references` [EXTRACTED]
- [[r_2]] - `defines` [EXTRACTED]
- [[ray_hits()]] - `references` [EXTRACTED]
- [[ring_point()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_287