---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Community 279"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# Frame3

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Frame3` · in [[vec.h]] · [include/fieldgeom/core/vec.h:42](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:42)

```cpp
// A right-handed orthonormal frame. It doubles as a rigid transform: the motion that carries the
// world frame onto this frame, p -> origin + p.x * x + p.y * y + p.z * z.
struct Frame3 {
  Vec3 origin{};
  Vec3 x{1.0, 0.0, 0.0};
  Vec3 y{0.0, 1.0, 0.0};
  Vec3 z{0.0, 0.0, 1.0};
  friend constexpr bool operator==(const Frame3&, const Frame3&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-build()_3]] - `references` [EXTRACTED]
- [[dot-face()_4]] - `references` [EXTRACTED]
- [[dot-frame()_3]] - `references` [EXTRACTED]
- [[dot-frame()_1]] - `references` [EXTRACTED]
- [[dot-frame()_2]] - `references` [EXTRACTED]
- [[dot-place()]] - `references` [EXTRACTED]
- [[Arc]] - `references` [EXTRACTED]
- [[Carrier]] - `references` [EXTRACTED]
- [[Counter]] - `references` [EXTRACTED]
- [[Counter_1]] - `references` [EXTRACTED]
- [[Curve_1]] - `references` [EXTRACTED]
- [[Curve]] - `references` [EXTRACTED]
- [[Fingerprint]] - `references` [EXTRACTED]
- [[Framesadd()]] - `references` [EXTRACTED]
- [[Frameschain()]] - `references` [EXTRACTED]
- [[One_1]] - `references` [EXTRACTED]
- [[Place]] - `references` [EXTRACTED]
- [[Placed_2]] - `references` [EXTRACTED]
- [[PlacedScene]] - `references` [EXTRACTED]
- [[Readerframe()]] - `references` [EXTRACTED]
- [[Readerplacement_frame()]] - `references` [EXTRACTED]
- [[SliceRequest]] - `references` [EXTRACTED]
- [[Stand]] - `references` [EXTRACTED]
- [[Stands]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[Surface]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[TEST()_51]] - `references` [EXTRACTED]
- [[Term]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[about()]] - `references` [EXTRACTED]
- [[about_x()]] - `references` [EXTRACTED]
- [[about_z()]] - `references` [EXTRACTED]
- [[about_z()_1]] - `references` [EXTRACTED]
- [[add()_1]] - `references` [EXTRACTED]
- [[add_conic()]] - `references` [EXTRACTED]
- [[add_hyperbola()]] - `references` [EXTRACTED]
- [[add_parabola()]] - `references` [EXTRACTED]
- [[add_round()]] - `references` [EXTRACTED]
- [[any_place()]] - `references` [EXTRACTED]
- [[any_place()_1]] - `references` [EXTRACTED]
- [[any_place()_3]] - `references` [EXTRACTED]
- [[any_place()_2]] - `references` [EXTRACTED]
- [[arc_frame()]] - `references` [EXTRACTED]
- [[code_of()]] - `references` [EXTRACTED]
- [[collect()]] - `references` [EXTRACTED]
- [[compose()]] - `references` [EXTRACTED]
- [[ellipse()]] - `references` [EXTRACTED]
- [[frame()]] - `references` [EXTRACTED]
- [[frame_about()]] - `references` [EXTRACTED]
- [[frame_along()]] - `references` [EXTRACTED]
- [[frame_of()_2]] - `references` [EXTRACTED]
- [[frame_of()_1]] - `references` [EXTRACTED]
- [[frame_of()]] - `references` [EXTRACTED]
- [[from_axis()]] - `references` [EXTRACTED]
- [[from_frame()]] - `references` [EXTRACTED]
- [[half_turn()]] - `references` [EXTRACTED]
- [[impl__1]] - `references` [EXTRACTED]
- [[in_frame()]] - `references` [EXTRACTED]
- [[inside()_2]] - `references` [EXTRACTED]
- [[inverse()]] - `references` [EXTRACTED]
- [[local()_1]] - `references` [EXTRACTED]
- [[make_frame()]] - `references` [EXTRACTED]
- [[make_stretch()_1]] - `references` [EXTRACTED]
- [[onto_itself()]] - `references` [EXTRACTED]
- [[origin_4]] - `defines` [EXTRACTED]
- [[orthonormality_error()]] - `references` [EXTRACTED]
- [[outline()_1]] - `references` [EXTRACTED]
- [[own_frame()]] - `references` [EXTRACTED]
- [[place()_1]] - `references` [EXTRACTED]
- [[place_text()]] - `references` [EXTRACTED]
- [[placed()]] - `references` [EXTRACTED]
- [[placed()_2]] - `references` [EXTRACTED]
- [[placed()_4]] - `references` [EXTRACTED]
- [[placed()_3]] - `references` [EXTRACTED]
- [[placed()_5]] - `references` [EXTRACTED]
- [[random_frame()_1]] - `references` [EXTRACTED]
- [[random_frame()_2]] - `references` [EXTRACTED]
- [[random_frame()]] - `references` [EXTRACTED]
- [[rotate()]] - `references` [EXTRACTED]
- [[seen_from()]] - `references` [EXTRACTED]
- [[to_frame()]] - `references` [EXTRACTED]
- [[to_local()]] - `references` [EXTRACTED]
- [[to_world()_1]] - `references` [EXTRACTED]
- [[turn()_1]] - `references` [EXTRACTED]
- [[turned()_2]] - `references` [EXTRACTED]
- [[turned()_1]] - `references` [EXTRACTED]
- [[turned_about_own_z()]] - `references` [EXTRACTED]
- [[vec.h]] - `contains` [EXTRACTED]
- [[world_to_frame()]] - `references` [EXTRACTED]
- [[x_14]] - `defines` [EXTRACTED]
- [[y_11]] - `defines` [EXTRACTED]
- [[z_13]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279