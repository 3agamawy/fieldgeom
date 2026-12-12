---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Community 20"
location: "L24"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_20
---

# cross()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.h]] · [include/fieldgeom/core/vec.h:24](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:24)

```cpp
constexpr Vec3 cross(Vec3 a, Vec3 b) {
  return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
```
<!-- context:end -->

## Connections
- [[dot-across()]] - `calls` [INFERRED]
- [[dot-circle()]] - `calls` [INFERRED]
- [[dot-corners()_3]] - `calls` [INFERRED]
- [[dot-edge()_3]] - `calls` [INFERRED]
- [[dot-end()]] - `calls` [INFERRED]
- [[dot-link()_1]] - `calls` [INFERRED]
- [[dot-make_triangles()]] - `calls` [INFERRED]
- [[dot-meet_plane()]] - `calls` [INFERRED]
- [[dot-meet_turned()]] - `calls` [INFERRED]
- [[dot-one_side()]] - `calls` [INFERRED]
- [[dot-place()_2]] - `calls` [INFERRED]
- [[dot-reaches()]] - `calls` [INFERRED]
- [[dot-rim()]] - `calls` [INFERRED]
- [[dot-settle()_1]] - `calls` [INFERRED]
- [[dot-slice()]] - `calls` [INFERRED]
- [[PatchFacemiddle()]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[add_line()]] - `calls` [INFERRED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[axes()]] - `calls` [INFERRED]
- [[basis()_2]] - `calls` [INFERRED]
- [[basis()_3]] - `calls` [INFERRED]
- [[by_the_field()]] - `calls` [INFERRED]
- [[corners()]] - `calls` [INFERRED]
- [[creases()]] - `calls` [INFERRED]
- [[curvature()_1]] - `calls` [INFERRED]
- [[curvature()_2]] - `calls` [INFERRED]
- [[export_mesh()]] - `calls` [INFERRED]
- [[find_ends()]] - `calls` [INFERRED]
- [[follow()_1]] - `calls` [INFERRED]
- [[followed()]] - `calls` [INFERRED]
- [[frame_about()]] - `calls` [INFERRED]
- [[frame_along()]] - `calls` [INFERRED]
- [[from_revolution()]] - `calls` [INFERRED]
- [[grows_at()]] - `calls` [INFERRED]
- [[keep_one_stretch()]] - `calls` [INFERRED]
- [[left_of()]] - `calls` [INFERRED]
- [[make_frame()]] - `calls` [INFERRED]
- [[meet()_1]] - `calls` [INFERRED]
- [[parallel()]] - `calls` [INFERRED]
- [[plane_cylinder()]] - `calls` [INFERRED]
- [[reach()]] - `calls` [INFERRED]
- [[same_axis()]] - `calls` [INFERRED]
- [[short_arc()]] - `calls` [INFERRED]
- [[side_by_nearest()]] - `calls` [INFERRED]
- [[solve()]] - `calls` [INFERRED]
- [[stl_bytes()]] - `calls` [INFERRED]
- [[touching_point()]] - `calls` [INFERRED]
- [[vec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_20