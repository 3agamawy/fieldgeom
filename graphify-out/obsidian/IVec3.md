---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 95"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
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
- [[dot-apply()]] - `references` [EXTRACTED]
- [[dot-box()_1]] - `method` [EXTRACTED]
- [[dot-contains()_1]] - `method` [EXTRACTED]
- [[dot-is_valid()]] - `method` [EXTRACTED]
- [[dot-linear()]] - `references` [EXTRACTED]
- [[dot-mid()]] - `method` [EXTRACTED]
- [[dot-transposed()]] - `references` [EXTRACTED]
- [[Detail]] - `references` [EXTRACTED]
- [[Foot]] - `references` [EXTRACTED]
- [[IAffine]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[LeafSample]] - `references` [EXTRACTED]
- [[Sample]] - `references` [EXTRACTED]
- [[box_foot()]] - `references` [EXTRACTED]
- [[capsule_foot()]] - `references` [EXTRACTED]
- [[cone_foot()]] - `references` [EXTRACTED]
- [[cylinder_foot()]] - `references` [EXTRACTED]
- [[direction()]] - `references` [EXTRACTED]
- [[dot()_1]] - `references` [EXTRACTED]
- [[eval()]] - `references` [EXTRACTED]
- [[field_range()]] - `references` [EXTRACTED]
- [[foot()]] - `references` [EXTRACTED]
- [[hull()_1]] - `references` [EXTRACTED]
- [[inflate()]] - `references` [EXTRACTED]
- [[ivec.h]] - `contains` [EXTRACTED]
- [[leaf_range()]] - `references` [EXTRACTED]
- [[norm()_1]] - `references` [EXTRACTED]
- [[offer_cap()]] - `references` [EXTRACTED]
- [[operator+()]] - `references` [EXTRACTED]
- [[plane_foot()]] - `references` [EXTRACTED]
- [[rad()]] - `references` [EXTRACTED]
- [[radial()]] - `references` [EXTRACTED]
- [[range()]] - `references` [EXTRACTED]
- [[rho_of()]] - `references` [EXTRACTED]
- [[sphere_foot()]] - `references` [EXTRACTED]
- [[sqr_norm()]] - `references` [EXTRACTED]
- [[to_own()]] - `references` [EXTRACTED]
- [[to_world()_2]] - `references` [EXTRACTED]
- [[torus_foot()]] - `references` [EXTRACTED]
- [[witness()]] - `references` [EXTRACTED]
- [[x_3]] - `defines` [EXTRACTED]
- [[y_3]] - `defines` [EXTRACTED]
- [[z_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95