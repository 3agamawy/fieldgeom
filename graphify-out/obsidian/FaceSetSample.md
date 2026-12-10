---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 264"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_264
---

# FaceSetSample

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSetSample` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:55)

```cpp
struct FaceSetSample {
  // With d the true signed distance to the solid: d >= value.lo() when lower_ok, and
  // d <= value.hi() when upper_ok. Both are set unless a face that is not evaluated may be the
  // nearest one, or the solid is not closed. Where the surface passes through itself one of them
  // may be set alone: the nearest piece of the surface can lie inside the material, and the
  // boundary is then farther away than that piece.
  Interval value;
  bool lower_ok = false;
  bool upper_ok = false;
  // A box that contains a point of the surface, a nearest one up to the width of `value`.
  bool has_closest = false;
  IVec3 closest;
  double clear =
      0.0;        // no surface is nearer than this, and neither is a face that is not evaluated
  Vec3 gradient;  // unit vector: the direction in which the distance grows
  std::uint32_t face = kNoIndex;  // the nearest face: an index into Model::faces
  SignBy sign_by = SignBy::None;
  // What the file's gaps add to both ends of `value` here, in mm: twice the largest gap of the
  // faces that could be the nearest, and the rounding of frames (docs/specs/P2.md, section 14).
  double gaps = 0.0;
};
```
<!-- context:end -->

## Connections
- [[FaceSeteval()]] - `references` [EXTRACTED]
- [[FaceSeton_crossing_surface()]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[SignBy]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[clear_1]] - `defines` [EXTRACTED]
- [[closest_2]] - `defines` [EXTRACTED]
- [[face_18]] - `defines` [EXTRACTED]
- [[face_set.h]] - `contains` [EXTRACTED]
- [[gaps]] - `defines` [EXTRACTED]
- [[gradient_3]] - `defines` [EXTRACTED]
- [[has_closest_1]] - `defines` [EXTRACTED]
- [[lower_ok_1]] - `defines` [EXTRACTED]
- [[sign_by]] - `defines` [EXTRACTED]
- [[uint32_t_49]] - `references` [EXTRACTED]
- [[upper_ok_1]] - `defines` [EXTRACTED]
- [[value_5]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_264