---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 299"
location: "L286"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_299
---

# ApexSide

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:286](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:286)

```cpp
// Whether the apex of a cone belongs to the face, and how near the boundary comes to it.
//
// When the whole boundary lies on one side of the apex, the face lies on that half of the cone,
// which unrolls onto a plane with the apex at its centre. The apex then belongs to the face when
// the boundary goes around the axis an odd number of times, as a ruling from the apex then crosses
// the boundary an odd number of times. Each edge is taken as pieces whose control points lie
// within less than half a turn about the axis, seen from the axis: the piece then turns from its
// first control point to its last without passing the far side. A loop that keeps clear of the
// apex by much more than the gaps of the solid stays on one half of the cone, so one vertex of
// each loop says which half. Maybe when a piece is not so, or when the boundary comes near the
// apex or reaches both halves of the cone.
struct ApexSide {
  Tri in = Tri::Maybe;
  double clear = 0.0;  // no point of the boundary is nearer to the apex
};
```
<!-- context:end -->

## Connections
- [[Tri]] - `references` [EXTRACTED]
- [[apex_side()]] - `references` [EXTRACTED]
- [[clear_1]] - `defines` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[in_5]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_299