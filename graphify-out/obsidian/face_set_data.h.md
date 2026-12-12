---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# face_set_data.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/face_set_data.h](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h) · 215 lines

Recent commits:

- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-09 · `234ede7d3` · Box faces by their trimmed edges, decide the cone apex once
- 2026-12-08 · `835fad907` · Reader: solids that touch themselves, corners written twice and loops written the wrong way round
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-06 · `29ab9b77e` · face set: a hierarchy over the edges of a large face, and over the faces for rays
- 2026-12-06 · `9137e9217` · brep: faces with B-spline, hyperbola or parabola edges are evaluated
- 2026-12-05 · `72ee32b51` · brep: the face set, the field of an imported solid (P2 steps 3 to 8, 10)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// What a FaceSet holds after preparation. Internal to src/brep.
```

> [!abstract]- Full source (215 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // What a FaceSet holds after preparation. Internal to src/brep.
> #pragma once
>
> #include <cstdint>
> #include <limits>
> #include <memory>
> #include <vector>
>
> #include "fieldgeom/brep/bezier.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/brep/kernel.h"
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/brep/patch.h"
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
>   Stretch st;  // of a line, a circle or an ellipse
>   // An edge on a B-spline curve, a hyperbola or a parabola: its pieces in Data::curves. Then
>   // `st` says nothing.
>   std::uint32_t pieces = kNoIndex;
>   std::uint32_t v0 = kNoIndex;                   // the vertex where the stretch starts
>   std::uint32_t v1 = kNoIndex;                   // and where it ends
>   std::uint32_t face[2] = {kNoIndex, kNoIndex};  // the faces that use it
>   std::uint8_t uses = 0;  // more than 2: the surface touches itself along the edge. 255: or more
>   bool seam = false;      // used twice by one face: it lies inside that face and bounds nothing
>   Box3 box;               // contains the stretch and the two vertex points
> };
>
> // A node of a hierarchy of boxes: over the faces of the solid, or over the edges of one face.
> struct Node {
>   Box3 box;
>   std::uint32_t child[2] = {kNoIndex, kNoIndex};  // kNoIndex: a leaf
>   std::uint32_t first = 0;                        // leaf: its items are order[first .. first+count)
>   std::uint32_t count = 0;
> };
>
> // One use of an edge by a loop of a face.
> struct TrimUse {
>   std::uint32_t edge = kNoIndex;
>   bool along = true;  // the loop runs the edge in the direction of its stretch
> };
>
> // A point of a sphere or of a torus whose side of the face is known.
> struct KnownPoint {
>   Vec3 point;
>   bool inside = false;
>   std::uint8_t ring = 0;  // torus: the ring the point lies on (trim.cpp)
> };
>
> struct PFace {
>   std::uint32_t model_face = kNoIndex;
>   bool exact = false;  // evaluated. Otherwise only the box counts
>   bool boxed = false;  // `box` contains the whole face
>   SurfaceGeom g;
>   // A freeform face. Then `g` says nothing, and neither do `known`, `around` and `tube`.
>   std::shared_ptr<const PatchFace> free;
>   std::vector<Box3> parts;  // freeform: boxes that together hold the face
>   double sense = 1.0;       // +1: the face's normal is its surface's normal. -1: the opposite
>   // The edges that bound the face, seams left out. Empty: the face is the whole surface.
>   std::vector<TrimUse> trim;
>   // Sphere: where the arcs of the trim test end. Torus: the same, for a face that is no
>   // rectangle in the two angles. Empty on a torus: the face is that rectangle.
>   std::vector<KnownPoint> known;
>   // Torus: the face as a rectangle in the two angles. `around` is its part of the turn about
>   // the axis, `tube` its part of the turn about the tube's centre circle.
>   Stretch around;
>   Stretch tube;
>   // Cone: whether the apex belongs to the face, decided once from how often the boundary goes
>   // around the axis, and how near the boundary comes to the apex. A point of the surface nearer
>   // to the apex than `apex_clear` is on the apex's side.
>   Tri apex = Tri::Maybe;
>   double apex_clear = 0.0;
>   Box3 box;
>   // The hierarchy over `trim`, for a face with many edges. Empty: the edges are gone through one
>   // by one. nodes[0] is the root, and `order` holds positions in `trim`.
>   std::vector<Node> nodes;
>   std::vector<std::uint32_t> order;
> };
> // A face with more edges than this gets a hierarchy over them.
> inline constexpr std::size_t kFlatTrim = 12;
>
> // Calls `visit` with the position in f.trim of every edge that `skip` does not rule out by its
> // box. `skip` is asked about the boxes of the hierarchy and then about each edge's own box, so
> // the edges visited are the same with and without a hierarchy as long as a box that is skipped
> // holds no box that is not. `visit` returns false to stop, and then so does this.
> template <class Skip, class Visit>
> bool for_edges(const std::vector<PEdge>& edges, const PFace& f, const Skip& skip,
>                const Visit& visit) {
>   const auto one = [&](std::uint32_t i) { return skip(edges[f.trim[i].edge].box) || visit(i); };
>   if (f.nodes.empty()) {
>     for (std::uint32_t i = 0; i < f.trim.size(); ++i) {
>       if (!one(i)) {
>         return false;
>       }
>     }
>     return true;
>   }
>   std::uint32_t stack[64];  // the hierarchy halves its items at every level: 32 levels at most
>   int depth = 0;
>   stack[depth++] = 0;
>   while (depth > 0) {
>     const Node& node = f.nodes[stack[--depth]];
>     if (skip(node.box)) {
>       continue;
>     }
>     if (node.child[0] != kNoIndex) {
>       stack[depth++] = node.child[1];
>       stack[depth++] = node.child[0];
>       continue;
>     }
>     for (std::uint32_t i = 0; i < node.count; ++i) {
>       if (!one(f.order[node.first + i])) {
>         return false;
>       }
>     }
>   }
>   return true;
> }
>
> struct FaceSet::Data {
>   FaceSetInfo info;
>   std::vector<PVertex> vertices;
>   std::vector<PEdge> edges;
>   std::vector<PieceCurve> curves;       // the edges that are no line, circle or ellipse
>   std::vector<PFace> faces;             // in the order of the solid's shells
>   std::vector<std::uint32_t> of_model;  // Model::faces index -> faces index, or kNoIndex
>   std::vector<std::uint32_t> exact;     // the faces that are evaluated
>   std::vector<std::uint32_t> boxes;     // the faces that are not, with a box
>   std::vector<Node> nodes;              // the hierarchy over `exact`. nodes[0] is the root
>   std::vector<std::uint32_t> order;
>   double flip = 1.0;   // -1: the solid is written inside out
>   double slack = 0.0;  // added to both ends of every distance: tolerance and frame rounding
>   double reach = 0.0;  // the largest coordinate of the solid, for that rounding
>   // The faces with a gap, largest first (docs/specs/P2.md, section 14). Decisions still use
>   // `slack`; a stated bound adds only the gaps of the faces that could be the nearest.
>   struct Loose {
>     double gap;          // in mm, at most info.tolerance
>     Box3 box;            // holds the face, or everything when it has no box
>     std::uint32_t face;  // index into `faces`
>   };
>   std::vector<Loose> loose;
> };
>
> // The point of an edge nearest to p, whatever the edge's curve.
> inline Nearest nearest_on(const FaceSet::Data& d, const PEdge& e, const Vec3& p) {
>   return e.pieces == kNoIndex ? nearest_on(e.st, p) : nearest_on(d.curves[e.pieces], p);
> }
>
> // The normal of the face's surface at its point nearest to x, for every x in the box. False where
> // there is none or it cannot be told.
> inline bool face_normal(const PFace& f, const IVec3& x, IVec3& normal) {
>   return f.free == nullptr ? normal_at(f.g, x, normal)
>                            : f.free->normal_near(x.mid(), rad(x), normal);
> }
>
> // Is the point of the face's surface that q encloses inside the face? q is a thin box.
> Tri in_trim(const FaceSet::Data& d, const PFace& f, const IVec3& q);
>
> // A torus face that is no rectangle in its two angles is asked along two ways on the torus:
> // from the point along its own turn about the tube to a ring, which is a circle about the axis
> // at a fixed place of the tube, and along that ring to a point whose side is known. There are
> // kRings rings to choose from.
> inline constexpr int kRings = 3;
> // The point of a ring that lies on the same turn about the tube as p, after p is turned about
> // the axis by `sixths` sixths of a turn.
> Vec3 ring_point(const SurfaceGeom& g, const Vec3& p, int ring, int sixths);
> // Does the way from q to the ring cross the face's boundary an odd number of times?
> Tri torus_to_ring(const FaceSet::Data& d, const PFace& f, const IVec3& q, int ring);
> // The same for the way along the ring, from the turn about the tube that a lies on to the one
> // b lies on. Maybe as well when the two are close together or opposite each other.
> Tri torus_along_ring(const FaceSet::Data& d, const PFace& f, const IVec3& a, const IVec3& b,
>                      int ring);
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
- [[Memory_5]] - `imports` [EXTRACTED]
- [[Node_1]] - `contains` [EXTRACTED]
- [[PEdge]] - `contains` [EXTRACTED]
- [[PFace]] - `contains` [EXTRACTED]
- [[PVertex]] - `contains` [EXTRACTED]
- [[TrimUse]] - `contains` [EXTRACTED]
- [[bezier.h]] - `imports` [EXTRACTED]
- [[both()]] - `contains` [EXTRACTED]
- [[brepcurvature.cpp]] - `imports` [EXTRACTED]
- [[bricks_build.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[face_normal()]] - `contains` [EXTRACTED]
- [[face_set.cpp]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[face_set_build.cpp]] - `imports` [EXTRACTED]
- [[for_edges()]] - `contains` [EXTRACTED]
- [[freeform_trial.cpp]] - `imports` [EXTRACTED]
- [[freeform_trial.cpp_1]] - `imports` [EXTRACTED]
- [[interval.h]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[kernel.h]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[model_37]] - `imports` [EXTRACTED]
- [[nearest_on()]] - `contains` [EXTRACTED]
- [[patch.h]] - `imports` [EXTRACTED]
- [[positive()]] - `contains` [EXTRACTED]
- [[to_frame()]] - `contains` [EXTRACTED]
- [[trim.cpp]] - `imports` [EXTRACTED]
- [[turn()_1]] - `contains` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185