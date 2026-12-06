---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Edge Tessellation"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Edge_Tessellation
---

# face_set_data.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/face_set_data.h](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h) · 116 lines

Recent commits:

- 2026-12-05 · `72ee32b5` · brep: the face set, the field of an imported solid (P2 steps 3 to 8, 10)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// What a FaceSet holds after preparation. Internal to src/brep.
```

> [!abstract]- Full source (116 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // What a FaceSet holds after preparation. Internal to src/brep.
> #pragma once
>
> #include <cstdint>
> #include <limits>
> #include <vector>
>
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/brep/kernel.h"
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/core/interval.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::brep {
>
> inline constexpr double kInf = std::numeric_limits<double>::infinity();
>
> // A point in the frame's own coordinates, and back. The frame is taken to be orthonormal, which
> // the reader's frames are to within rounding. FaceSet covers that rounding in its bound.
> inline IVec3 to_frame(const Frame3& f, const IVec3& p) {
>   const IVec3 d = p - IVec3(f.origin);
>   return {dot(d, IVec3(f.x)), dot(d, IVec3(f.y)), dot(d, IVec3(f.z))};
> }
> inline IVec3 turn(const Frame3& f, const IVec3& l) {
>   return l.x * IVec3(f.x) + l.y * IVec3(f.y) + l.z * IVec3(f.z);
> }
>
> inline Tri positive(const Interval& v) {
>   return v.lo() > 0.0 ? Tri::Yes : (v.hi() < 0.0 ? Tri::No : Tri::Maybe);
> }
> inline Tri both(Tri a, Tri b) {
>   if (a == Tri::No || b == Tri::No) {
>     return Tri::No;
>   }
>   return (a == Tri::Yes && b == Tri::Yes) ? Tri::Yes : Tri::Maybe;
> }
>
> struct PVertex {
>   Vec3 point;
>   // The sum of the outward normals of the faces around the vertex, each weighted by the angle
>   // the face takes up there. A point whose nearest surface point is this vertex is outside
>   // exactly when it lies on the side this vector points to.
>   IVec3 normal;
>   bool decided = false;  // false: the sign cannot be taken from this vertex
> };
>
> struct PEdge {
>   Stretch st;
>   std::uint32_t v0 = kNoIndex;                   // the vertex where the stretch starts
>   std::uint32_t v1 = kNoIndex;                   // and where it ends
>   std::uint32_t face[2] = {kNoIndex, kNoIndex};  // the faces that use it
>   std::uint8_t uses = 0;
>   bool seam = false;  // used twice by one face: it lies inside that face and bounds nothing
> };
>
> // One use of an edge by a loop of a face.
> struct TrimUse {
>   std::uint32_t edge = kNoIndex;
>   bool along = true;  // the loop runs the edge in the direction of its stretch
> };
>
> // A direction from the centre of a sphere whose side of the face is known.
> struct KnownPoint {
>   Vec3 point;
>   bool inside = false;
> };
>
> struct PFace {
>   std::uint32_t model_face = kNoIndex;
>   bool exact = false;  // evaluated. Otherwise only the box counts
>   bool boxed = false;  // `box` contains the whole face
>   SurfaceGeom g;
>   double sense = 1.0;  // +1: the face's normal is its surface's normal. -1: the opposite
>   // The edges that bound the face, seams left out. Empty: the face is the whole surface.
>   std::vector<TrimUse> trim;
>   std::vector<KnownPoint> known;  // sphere: where the arcs of the trim test end
>   // Torus: the face is a rectangle in the two angles. `around` is its part of the turn about
>   // the axis, `tube` its part of the turn about the tube's centre circle.
>   Stretch around;
>   Stretch tube;
>   Box3 box;
> };
>
> struct Node {
>   Box3 box;
>   std::uint32_t child[2] = {kNoIndex, kNoIndex};  // kNoIndex: a leaf
>   std::uint32_t first = 0;                        // leaf: its faces are order[first .. first+count)
>   std::uint32_t count = 0;
> };
>
> struct FaceSet::Data {
>   FaceSetInfo info;
>   std::vector<PVertex> vertices;
>   std::vector<PEdge> edges;
>   std::vector<PFace> faces;             // in the order of the solid's shells
>   std::vector<std::uint32_t> of_model;  // Model::faces index -> faces index, or kNoIndex
>   std::vector<std::uint32_t> exact;     // the faces that are evaluated
>   std::vector<std::uint32_t> boxes;     // the faces that are not, with a box
>   std::vector<Node> nodes;              // the hierarchy over `exact`. nodes[0] is the root
>   std::vector<std::uint32_t> order;
>   double flip = 1.0;   // -1: the solid is written inside out
>   double slack = 0.0;  // added to both ends of every distance: tolerance and frame rounding
>   double reach = 0.0;  // the largest coordinate of the solid, for that rounding
> };
>
> // Is the point of the face's surface that q encloses inside the face? q is a thin box.
> Tri in_trim(const FaceSet::Data& d, const PFace& f, const IVec3& q);
>
> // A lower bound of the distance from p to anything in the box. Never above the value it gives
> // for a box inside this one.
> double box_distance(const Box3& b, const Vec3& p);
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[FaceSetData]] - `contains` [EXTRACTED]
- [[KnownPoint]] - `contains` [EXTRACTED]
- [[Node_1]] - `contains` [EXTRACTED]
- [[PEdge]] - `contains` [EXTRACTED]
- [[PFace]] - `contains` [EXTRACTED]
- [[PVertex]] - `contains` [EXTRACTED]
- [[TrimUse]] - `contains` [EXTRACTED]
- [[both()]] - `contains` [EXTRACTED]
- [[brepmodel.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[face_set.cpp]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[face_set_build.cpp]] - `imports` [EXTRACTED]
- [[interval.h]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[kernel.h]] - `imports` [EXTRACTED]
- [[limits]] - `imports` [EXTRACTED]
- [[positive()]] - `contains` [EXTRACTED]
- [[to_frame()]] - `contains` [EXTRACTED]
- [[trim.cpp]] - `imports` [EXTRACTED]
- [[turn()]] - `contains` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_66]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Edge_Tessellation