---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Community 99"
location: "L10"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_99
---

# Vec3

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Vec3` · in [[vec.h]] · [include/fieldgeom/core/vec.h:10](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:10)

```cpp
struct Vec3 {
  double x = 0.0;
  double y = 0.0;
  double z = 0.0;
  friend constexpr bool operator==(const Vec3&, const Vec3&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-IVec3()]] - `references` [EXTRACTED]
- [[dot-contains()]] - `references` [EXTRACTED]
- [[dot-contains()_1]] - `references` [EXTRACTED]
- [[dot-corners()]] - `references` [EXTRACTED]
- [[dot-eval()_2]] - `references` [EXTRACTED]
- [[dot-mid()]] - `references` [EXTRACTED]
- [[dot-vec()]] - `references` [EXTRACTED]
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[Box_1]] - `references` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Closest]] - `references` [EXTRACTED]
- [[Cloud]] - `references` [EXTRACTED]
- [[Engineevaluate()]] - `references` [EXTRACTED]
- [[EvalJobImpl]] - `references` [EXTRACTED]
- [[Extent]] - `references` [EXTRACTED]
- [[FacePoint]] - `references` [EXTRACTED]
- [[FaceSeteval()]] - `references` [EXTRACTED]
- [[FaceSetin_trim()]] - `references` [EXTRACTED]
- [[FaceSetinside_by_rays()]] - `references` [EXTRACTED]
- [[FaceSetSample]] - `references` [EXTRACTED]
- [[Foot_1]] - `references` [EXTRACTED]
- [[Form]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Hand]] - `references` [EXTRACTED]
- [[KnownPoint]] - `references` [EXTRACTED]
- [[LeafSample]] - `references` [EXTRACTED]
- [[ModelCheck]] - `references` [EXTRACTED]
- [[PVertex]] - `references` [EXTRACTED]
- [[Patch]] - `references` [EXTRACTED]
- [[Reach]] - `references` [EXTRACTED]
- [[Readerdirection3()]] - `references` [EXTRACTED]
- [[Readerpoint3()]] - `references` [EXTRACTED]
- [[Ring]] - `references` [EXTRACTED]
- [[Sample_1]] - `references` [EXTRACTED]
- [[Sample]] - `references` [EXTRACTED]
- [[SurfaceCloud]] - `references` [EXTRACTED]
- [[TEST()_12]] - `references` [EXTRACTED]
- [[Vertex]] - `references` [EXTRACTED]
- [[any_perpendicular()]] - `references` [EXTRACTED]
- [[assembly_points()]] - `references` [EXTRACTED]
- [[at()_1]] - `references` [EXTRACTED]
- [[at()]] - `references` [EXTRACTED]
- [[at()_2]] - `references` [EXTRACTED]
- [[box_between()]] - `references` [EXTRACTED]
- [[box_distance()]] - `references` [EXTRACTED]
- [[brute_nearest()]] - `references` [EXTRACTED]
- [[by_definition()]] - `references` [EXTRACTED]
- [[by_rays()]] - `references` [EXTRACTED]
- [[changes_sign_near()]] - `references` [EXTRACTED]
- [[chart()]] - `references` [EXTRACTED]
- [[circle()]] - `references` [EXTRACTED]
- [[closest_point()]] - `references` [EXTRACTED]
- [[compare()]] - `references` [EXTRACTED]
- [[cone_distance()]] - `references` [EXTRACTED]
- [[cross()_2]] - `references` [EXTRACTED]
- [[cylinder_at()]] - `references` [EXTRACTED]
- [[distance_to()]] - `references` [EXTRACTED]
- [[distance_to_chord()]] - `references` [EXTRACTED]
- [[distance_to_polyline()]] - `references` [EXTRACTED]
- [[distance_to_segment()]] - `references` [EXTRACTED]
- [[dot()_2]] - `references` [EXTRACTED]
- [[edge_polyline()]] - `references` [EXTRACTED]
- [[edge_sign()]] - `references` [EXTRACTED]
- [[evaluate()]] - `references` [EXTRACTED]
- [[evaluate_with()]] - `references` [EXTRACTED]
- [[expect_foot()]] - `references` [EXTRACTED]
- [[expect_nearest()]] - `references` [EXTRACTED]
- [[expect_vec()]] - `references` [EXTRACTED]
- [[foot()_1]] - `references` [EXTRACTED]
- [[grow()]] - `references` [EXTRACTED]
- [[half_space()]] - `references` [EXTRACTED]
- [[hit_face()]] - `references` [EXTRACTED]
- [[implicit()]] - `references` [EXTRACTED]
- [[inside()]] - `references` [EXTRACTED]
- [[is_finite()]] - `references` [EXTRACTED]
- [[leaf_eval()]] - `references` [EXTRACTED]
- [[length_of()]] - `references` [EXTRACTED]
- [[loop_points()]] - `references` [EXTRACTED]
- [[make_frame()_1]] - `references` [EXTRACTED]
- [[moved()]] - `references` [EXTRACTED]
- [[nearest()]] - `references` [EXTRACTED]
- [[nearest()_1]] - `references` [EXTRACTED]
- [[nearest_face()]] - `references` [EXTRACTED]
- [[nearest_on()]] - `references` [EXTRACTED]
- [[norm()_2]] - `references` [EXTRACTED]
- [[on_twin_surface()]] - `references` [EXTRACTED]
- [[operator+()_1]] - `references` [EXTRACTED]
- [[parameter_of()_1]] - `references` [EXTRACTED]
- [[parameter_of()]] - `references` [EXTRACTED]
- [[placed()]] - `references` [EXTRACTED]
- [[plain_field()]] - `references` [EXTRACTED]
- [[plain_value()]] - `references` [EXTRACTED]
- [[point()]] - `references` [EXTRACTED]
- [[point_at()_2]] - `references` [EXTRACTED]
- [[point_at()]] - `references` [EXTRACTED]
- [[probe()_1]] - `references` [EXTRACTED]
- [[quarter()]] - `references` [EXTRACTED]
- [[query_points()]] - `references` [EXTRACTED]
- [[random_direction()]] - `references` [EXTRACTED]
- [[random_point()]] - `references` [EXTRACTED]
- [[random_vec()]] - `references` [EXTRACTED]
- [[ray_hits()]] - `references` [EXTRACTED]
- [[ray_may_meet()]] - `references` [EXTRACTED]
- [[read_points()]] - `references` [EXTRACTED]
- [[rect()]] - `references` [EXTRACTED]
- [[rotate()]] - `references` [EXTRACTED]
- [[slice_points()]] - `references` [EXTRACTED]
- [[solid_points()]] - `references` [EXTRACTED]
- [[some_points()]] - `references` [EXTRACTED]
- [[spline_polyline()]] - `references` [EXTRACTED]
- [[stretch()]] - `references` [EXTRACTED]
- [[text_of()]] - `references` [EXTRACTED]
- [[to_boundary()]] - `references` [EXTRACTED]
- [[to_local()]] - `references` [EXTRACTED]
- [[to_world()]] - `references` [EXTRACTED]
- [[travel()]] - `references` [EXTRACTED]
- [[truth()]] - `references` [EXTRACTED]
- [[vec()]] - `references` [EXTRACTED]
- [[vec.h]] - `contains` [EXTRACTED]
- [[vector()]] - `references` [EXTRACTED]
- [[vector()_1]] - `references` [EXTRACTED]
- [[vertex_sign()]] - `references` [EXTRACTED]
- [[winding()]] - `references` [EXTRACTED]
- [[write_json()]] - `references` [EXTRACTED]
- [[write_text()]] - `references` [EXTRACTED]
- [[x_5]] - `defines` [EXTRACTED]
- [[y_4]] - `defines` [EXTRACTED]
- [[z_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_99