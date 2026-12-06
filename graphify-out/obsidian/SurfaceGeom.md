---
source_file: "include/fieldgeom/brep/kernel.h"
type: "code"
community: "Fixture Solid Builders"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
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
- [[Frame3]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[SurfaceKind]] - `references` [EXTRACTED]
- [[big]] - `defines` [EXTRACTED]
- [[box_of()_1]] - `references` [EXTRACTED]
- [[cone_distance()]] - `references` [EXTRACTED]
- [[expect_foot()]] - `references` [EXTRACTED]
- [[face_box()]] - `references` [EXTRACTED]
- [[foot()_1]] - `references` [EXTRACTED]
- [[frame_1]] - `defines` [EXTRACTED]
- [[implicit()]] - `references` [EXTRACTED]
- [[k_1]] - `defines` [EXTRACTED]
- [[kernel.h]] - `contains` [EXTRACTED]
- [[kind_8]] - `defines` [EXTRACTED]
- [[normal_at()]] - `references` [EXTRACTED]
- [[prepare()]] - `references` [EXTRACTED]
- [[r]] - `defines` [EXTRACTED]
- [[ray_hits()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders