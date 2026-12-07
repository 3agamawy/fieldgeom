---
source_file: "include/fieldgeom/brep/kernel.h"
type: "code"
community: "Community 30"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_30
---

# SurfaceGeom

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::SurfaceGeom` · in [[kernel.h]] · [include/fieldgeom/brep/kernel.h:76](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/kernel.h:76)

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
- [[dot-beats()]] - `references` [EXTRACTED]
- [[dot-feet_of()]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[SurfaceKind]] - `references` [EXTRACTED]
- [[bend()]] - `references` [EXTRACTED]
- [[big_1]] - `defines` [EXTRACTED]
- [[box_of()]] - `references` [EXTRACTED]
- [[cone_distance()]] - `references` [EXTRACTED]
- [[expect_foot()]] - `references` [EXTRACTED]
- [[face_box()]] - `references` [EXTRACTED]
- [[foot()]] - `references` [EXTRACTED]
- [[frame_3]] - `defines` [EXTRACTED]
- [[implicit()]] - `references` [EXTRACTED]
- [[k]] - `defines` [EXTRACTED]
- [[kernel.h]] - `contains` [EXTRACTED]
- [[kind_11]] - `defines` [EXTRACTED]
- [[normal_at()]] - `references` [EXTRACTED]
- [[prepare()]] - `references` [EXTRACTED]
- [[r]] - `defines` [EXTRACTED]
- [[ray_hits()]] - `references` [EXTRACTED]
- [[ring_point()]] - `references` [EXTRACTED]
- [[spread()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_30