---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 161"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_161
---

# FaceSetSample

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSetSample` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:47](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:47)

```cpp
struct FaceSetSample {
  // With d the true signed distance to the solid: d >= value.lo() when lower_ok, and
  // d <= value.hi() when upper_ok. Both are set unless a face that is not evaluated may be the
  // nearest one, or the solid is not closed.
  Interval value;
  bool lower_ok = false;
  bool upper_ok = false;
  // A box that contains a point of the surface, a nearest one up to the width of `value`.
  bool has_closest = false;
  IVec3 closest;
  Vec3 gradient;                  // unit vector: the direction in which the distance grows
  std::uint32_t face = kNoIndex;  // the nearest face: an index into Model::faces
  SignBy sign_by = SignBy::None;
};
```
<!-- context:end -->

## Connections
- [[FaceSeteval()]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[SignBy]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[closest_3]] - `defines` [EXTRACTED]
- [[face_5]] - `defines` [EXTRACTED]
- [[face_set.h]] - `contains` [EXTRACTED]
- [[gradient_4]] - `defines` [EXTRACTED]
- [[has_closest_1]] - `defines` [EXTRACTED]
- [[lower_ok_2]] - `defines` [EXTRACTED]
- [[sign_by]] - `defines` [EXTRACTED]
- [[uint32_t_11]] - `references` [EXTRACTED]
- [[upper_ok_2]] - `defines` [EXTRACTED]
- [[value_8]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_161