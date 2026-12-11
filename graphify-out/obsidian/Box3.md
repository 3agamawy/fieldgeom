---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 246"
location: "L18"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# Box3

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Box3` · in [[ivec.h]] · [include/fieldgeom/core/ivec.h:18](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:18)

```cpp
// An axis-aligned box. Empty when lo > hi in any coordinate.
struct Box3 {
  Vec3 lo{};
  Vec3 hi{};
  friend constexpr bool operator==(const Box3&, const Box3&) = default;

  static constexpr Box3 everything() {
    const double inf = std::numeric_limits<double>::infinity();
    return {{-inf, -inf, -inf}, {inf, inf, inf}};
  }
  constexpr bool contains(Vec3 p) const {
    return lo.x <= p.x && p.x <= hi.x && lo.y <= p.y && p.y <= hi.y && lo.z <= p.z && p.z <= hi.z;
  }
  constexpr bool is_finite() const {
    const double inf = std::numeric_limits<double>::infinity();
    return lo.x > -inf && lo.y > -inf && lo.z > -inf && hi.x < inf && hi.y < inf && hi.z < inf;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-IVec3()]] - `references` [EXTRACTED]
- [[dot-add()_8]] - `references` [EXTRACTED]
- [[dot-around()_2]] - `references` [EXTRACTED]
- [[dot-away()]] - `references` [EXTRACTED]
- [[dot-box()]] - `references` [EXTRACTED]
- [[dot-box()_4]] - `references` [EXTRACTED]
- [[dot-box()_3]] - `references` [EXTRACTED]
- [[dot-box()_2]] - `references` [EXTRACTED]
- [[dot-contains()]] - `method` [EXTRACTED]
- [[dot-emit()]] - `references` [EXTRACTED]
- [[dot-everything()]] - `method` [EXTRACTED]
- [[dot-is_finite()]] - `method` [EXTRACTED]
- [[dot-meeting()]] - `references` [EXTRACTED]
- [[dot-range()_6]] - `references` [EXTRACTED]
- [[dot-range()_3]] - `references` [EXTRACTED]
- [[dot-range()]] - `references` [EXTRACTED]
- [[dot-range()_1]] - `references` [EXTRACTED]
- [[dot-range()_4]] - `references` [EXTRACTED]
- [[dot-range()_5]] - `references` [EXTRACTED]
- [[dot-world_box()]] - `references` [EXTRACTED]
- [[Case_1]] - `references` [EXTRACTED]
- [[CrossingSearch]] - `references` [EXTRACTED]
- [[FaceSetInfo]] - `references` [EXTRACTED]
- [[Finder]] - `references` [EXTRACTED]
- [[Leaf_1]] - `references` [EXTRACTED]
- [[Leaf]] - `references` [EXTRACTED]
- [[Loaded]] - `references` [EXTRACTED]
- [[Loose]] - `references` [EXTRACTED]
- [[Node_3]] - `references` [EXTRACTED]
- [[Node_1]] - `references` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[PartOfFace]] - `references` [EXTRACTED]
- [[PatchExport]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[PatchFaceboxes()]] - `references` [EXTRACTED]
- [[Piece]] - `references` [EXTRACTED]
- [[Piece_3]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[Pieces]] - `references` [EXTRACTED]
- [[Place]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Readersurface_box()]] - `references` [EXTRACTED]
- [[ShortArc]] - `references` [EXTRACTED]
- [[Slot_1]] - `references` [EXTRACTED]
- [[Surface]] - `references` [EXTRACTED]
- [[Undo]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[add_line()]] - `references` [EXTRACTED]
- [[add_round()]] - `references` [EXTRACTED]
- [[bounds()]] - `references` [EXTRACTED]
- [[box_distance()]] - `references` [EXTRACTED]
- [[box_lower()]] - `references` [EXTRACTED]
- [[box_of()]] - `references` [EXTRACTED]
- [[box_of()_1]] - `references` [EXTRACTED]
- [[box_of()_2]] - `references` [EXTRACTED]
- [[edge_box()]] - `references` [EXTRACTED]
- [[expect_honest()]] - `references` [EXTRACTED]
- [[face_box()]] - `references` [EXTRACTED]
- [[finite()_1]] - `references` [EXTRACTED]
- [[follow()_1]] - `references` [EXTRACTED]
- [[followed()]] - `references` [EXTRACTED]
- [[grown()_3]] - `references` [EXTRACTED]
- [[grown()_1]] - `references` [EXTRACTED]
- [[grown()]] - `references` [EXTRACTED]
- [[hi_9]] - `defines` [EXTRACTED]
- [[holds()_1]] - `references` [EXTRACTED]
- [[holds()]] - `references` [EXTRACTED]
- [[hull()_1]] - `references` [EXTRACTED]
- [[in_box()_1]] - `references` [EXTRACTED]
- [[intersection()]] - `references` [EXTRACTED]
- [[ivec.h]] - `contains` [EXTRACTED]
- [[lo_9]] - `defines` [EXTRACTED]
- [[make_points()_1]] - `references` [EXTRACTED]
- [[make_points()]] - `references` [EXTRACTED]
- [[meet()_1]] - `references` [EXTRACTED]
- [[near_points()]] - `references` [EXTRACTED]
- [[overlap()]] - `references` [EXTRACTED]
- [[pipe_and_bend()]] - `references` [EXTRACTED]
- [[placed()]] - `references` [EXTRACTED]
- [[plane_cylinder()]] - `references` [EXTRACTED]
- [[points_around()_1]] - `references` [EXTRACTED]
- [[ray_may_meet()]] - `references` [EXTRACTED]
- [[size_of()]] - `references` [EXTRACTED]
- [[solid_points()]] - `references` [EXTRACTED]
- [[stretch_box()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246