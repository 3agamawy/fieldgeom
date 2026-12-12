---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 12"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_12
---

# IVec3

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IVec3` · in [[ivec.h]] · [include/fieldgeom/core/ivec.h:40](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:40)

```cpp
struct IVec3 {
  Interval x;
  Interval y;
  Interval z;

  constexpr IVec3() = default;
  constexpr IVec3(Interval x_, Interval y_, Interval z_) : x(x_), y(y_), z(z_) {}
  constexpr IVec3(Vec3 p) : x(p.x), y(p.y), z(p.z) {}  // NOLINT(google-explicit-constructor)
  constexpr explicit IVec3(const Box3& b)
      : x(b.lo.x, b.hi.x), y(b.lo.y, b.hi.y), z(b.lo.z, b.hi.z) {}

  Vec3 mid() const { return {x.mid(), y.mid(), z.mid()}; }
  constexpr Box3 box() const { return {{x.lo(), y.lo(), z.lo()}, {x.hi(), y.hi(), z.hi()}}; }
  constexpr bool is_valid() const { return x.is_valid() && y.is_valid() && z.is_valid(); }
  constexpr bool contains(Vec3 p) const {
    return x.contains(p.x) && y.contains(p.y) && z.contains(p.z);
  }
};
```
<!-- context:end -->

## Connections
- [[dot-IVec3()]] - `method` [EXTRACTED]
- [[dot-add()_5]] - `references` [EXTRACTED]
- [[dot-apply()_1]] - `references` [EXTRACTED]
- [[dot-box()_3]] - `method` [EXTRACTED]
- [[dot-contains()_1]] - `method` [EXTRACTED]
- [[dot-eval()_10]] - `references` [EXTRACTED]
- [[dot-is_valid()]] - `method` [EXTRACTED]
- [[dot-linear()_2]] - `references` [EXTRACTED]
- [[dot-mid()]] - `method` [EXTRACTED]
- [[dot-range()_10]] - `references` [EXTRACTED]
- [[dot-range()_9]] - `references` [EXTRACTED]
- [[dot-range_all()]] - `references` [EXTRACTED]
- [[dot-sampled()]] - `references` [EXTRACTED]
- [[dot-transposed()_1]] - `references` [EXTRACTED]
- [[Crossing]] - `references` [EXTRACTED]
- [[Detail]] - `references` [EXTRACTED]
- [[Ends_1]] - `references` [EXTRACTED]
- [[Ends]] - `references` [EXTRACTED]
- [[FaceSetSample]] - `references` [EXTRACTED]
- [[Foot]] - `references` [EXTRACTED]
- [[Foot_2]] - `references` [EXTRACTED]
- [[Framesmove()]] - `references` [EXTRACTED]
- [[IAffine]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[LeafSample]] - `references` [EXTRACTED]
- [[Nearest]] - `references` [EXTRACTED]
- [[PVertex]] - `references` [EXTRACTED]
- [[PatchFacenormal_near()]] - `references` [EXTRACTED]
- [[Path]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[PieceTangent]] - `references` [EXTRACTED]
- [[Sample]] - `references` [EXTRACTED]
- [[Swept]] - `references` [EXTRACTED]
- [[Sweptover()]] - `references` [EXTRACTED]
- [[Sweptplain()]] - `references` [EXTRACTED]
- [[SweptSample]] - `references` [EXTRACTED]
- [[TEST()_51]] - `references` [EXTRACTED]
- [[aim()]] - `references` [EXTRACTED]
- [[aim_radial()]] - `references` [EXTRACTED]
- [[along_move()]] - `references` [EXTRACTED]
- [[away()_1]] - `references` [EXTRACTED]
- [[away_from()]] - `references` [EXTRACTED]
- [[box_foot()]] - `references` [EXTRACTED]
- [[capsule_foot()]] - `references` [EXTRACTED]
- [[cone_foot()]] - `references` [EXTRACTED]
- [[cross()_1]] - `references` [EXTRACTED]
- [[crossings()_2]] - `references` [EXTRACTED]
- [[cylinder_foot()]] - `references` [EXTRACTED]
- [[direction()]] - `references` [EXTRACTED]
- [[divide()]] - `references` [EXTRACTED]
- [[dot()_1]] - `references` [EXTRACTED]
- [[edge_sign()]] - `references` [EXTRACTED]
- [[end_of()_2]] - `references` [EXTRACTED]
- [[end_of()_1]] - `references` [EXTRACTED]
- [[ends_of()]] - `references` [EXTRACTED]
- [[eval()]] - `references` [EXTRACTED]
- [[face_normal()]] - `references` [EXTRACTED]
- [[field_range()]] - `references` [EXTRACTED]
- [[foot()_2]] - `references` [EXTRACTED]
- [[from_frame()]] - `references` [EXTRACTED]
- [[hull()]] - `references` [EXTRACTED]
- [[hull_of()]] - `references` [EXTRACTED]
- [[in_plane()]] - `references` [EXTRACTED]
- [[in_ruled()]] - `references` [EXTRACTED]
- [[in_sphere()]] - `references` [EXTRACTED]
- [[in_torus()]] - `references` [EXTRACTED]
- [[in_trim()]] - `references` [EXTRACTED]
- [[inflate()]] - `references` [EXTRACTED]
- [[ivec.h]] - `contains` [EXTRACTED]
- [[leaf_range()]] - `references` [EXTRACTED]
- [[level()]] - `references` [EXTRACTED]
- [[local()_1]] - `references` [EXTRACTED]
- [[multiply()]] - `references` [EXTRACTED]
- [[nearest_on_circle()]] - `references` [EXTRACTED]
- [[nearest_on_ellipse()]] - `references` [EXTRACTED]
- [[nearest_on_line()]] - `references` [EXTRACTED]
- [[norm()_1]] - `references` [EXTRACTED]
- [[normal_at()]] - `references` [EXTRACTED]
- [[offer_cap()]] - `references` [EXTRACTED]
- [[offer_ends()]] - `references` [EXTRACTED]
- [[on_arc()]] - `references` [EXTRACTED]
- [[on_path()]] - `references` [EXTRACTED]
- [[operator+()_1]] - `references` [EXTRACTED]
- [[plane_foot()]] - `references` [EXTRACTED]
- [[point_at()_2]] - `references` [EXTRACTED]
- [[point_at()_4]] - `references` [EXTRACTED]
- [[rad()]] - `references` [EXTRACTED]
- [[radial()]] - `references` [EXTRACTED]
- [[range()]] - `references` [EXTRACTED]
- [[read_ends()]] - `references` [EXTRACTED]
- [[rho_of()]] - `references` [EXTRACTED]
- [[settle()]] - `references` [EXTRACTED]
- [[sphere_foot()]] - `references` [EXTRACTED]
- [[sqr_norm()]] - `references` [EXTRACTED]
- [[start_of()_1]] - `references` [EXTRACTED]
- [[start_of()]] - `references` [EXTRACTED]
- [[stationary()]] - `references` [EXTRACTED]
- [[to_frame()]] - `references` [EXTRACTED]
- [[to_own()]] - `references` [EXTRACTED]
- [[to_world()]] - `references` [EXTRACTED]
- [[torus_along_ring()]] - `references` [EXTRACTED]
- [[torus_foot()]] - `references` [EXTRACTED]
- [[torus_to_ring()]] - `references` [EXTRACTED]
- [[turn()_1]] - `references` [EXTRACTED]
- [[turned()_2]] - `references` [EXTRACTED]
- [[way_at()]] - `references` [EXTRACTED]
- [[witness()]] - `references` [EXTRACTED]
- [[x_2]] - `defines` [EXTRACTED]
- [[y_2]] - `defines` [EXTRACTED]
- [[z_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_12