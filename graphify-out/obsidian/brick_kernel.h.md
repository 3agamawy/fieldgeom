---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# brick_kernel.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/brick_kernel.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h) · 689 lines

Recent commits:

- 2026-12-10 · `83dcecce9` · bricks: solids without freeform faces do not pay for them on the GPU
- 2026-12-10 · `885821cf0` · bricks: a point the placed solids do not settle together is not called outside
- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-07 · `7bd63ef99` · bricks: several solids answered as one, and a second look in float64
- 2026-12-07 · `165e0bdd0` · bricks: far fewer points left over, and each says how far the surface is at least
- 2026-12-07 · `91951d363` · bricks: built level by level in small steps, on the processor or on the graphics card
- 2026-12-07 · `e0c3e662c` · bricks: one solid as float32 cells with a stated error, on the processor and on the graphics card

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The distance to an imported solid inside one brick, in float32. This header is compiled for the
// processor and for the graphics card, and uses only add, subtract, multiply, divide and square
// root, so both give the same bits (the CUDA build turns fused multiply-add off).
//
// A brick is a cube with a list of the faces, edges and corners that can be nearest to a point of
// it (src/brep/bricks_build.cpp). Everything in the list is written relative to the brick's
// centre. Where a formula would subtract two large nearly equal numbers, as a radius from the
// distance to a far axis, the large part was cancelled in float64 when the brick was built.
//
// Each feature answers only where its own nearest point lies on it: a face where the foot point
// is inside the face, an edge between its ends, and a corner everywhere. The distance is the
// smallest answer. Deciding "inside" wrongly right beside a boundary does not matter, because the
// boundary has its own entry there and is just as near.
//
// The list is a run of 32-bit words. An entry is a head word and then its numbers:
//   head        kind | flags << 4 | votes << 16
//   Plane       face votes | n c
//   Cylinder    face votes | a z R c | sense
//   Sphere      face votes | a R c | sense
//   Cone        face votes | a z R c | sense across along cos sin
//   Torus       face votes | a z R c | sense height r
//   Line        face | A d t0 t1 N
//   Circle      face | a z R c height NR NZ | n0 V0 n1 V1 (only with a flag kArc...)
//   Point       face | V N
//   Redo, Dark  face | lo hi
//   Patch       face tree | lo hi
// An edge on any other curve is a chain of short Line and Circle entries that stay within a proven
// distance of it (short_arc() in bezier.h). Where two of them meet, each also answers for points
```

> [!abstract]- Full source (689 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The distance to an imported solid inside one brick, in float32. This header is compiled for the
> // processor and for the graphics card, and uses only add, subtract, multiply, divide and square
> // root, so both give the same bits (the CUDA build turns fused multiply-add off).
> //
> // A brick is a cube with a list of the faces, edges and corners that can be nearest to a point of
> // it (src/brep/bricks_build.cpp). Everything in the list is written relative to the brick's
> // centre. Where a formula would subtract two large nearly equal numbers, as a radius from the
> // distance to a far axis, the large part was cancelled in float64 when the brick was built.
> //
> // Each feature answers only where its own nearest point lies on it: a face where the foot point
> // is inside the face, an edge between its ends, and a corner everywhere. The distance is the
> // smallest answer. Deciding "inside" wrongly right beside a boundary does not matter, because the
> // boundary has its own entry there and is just as near.
> //
> // The list is a run of 32-bit words. An entry is a head word and then its numbers:
> //   head        kind | flags << 4 | votes << 16
> //   Plane       face votes | n c
> //   Cylinder    face votes | a z R c | sense
> //   Sphere      face votes | a R c | sense
> //   Cone        face votes | a z R c | sense across along cos sin
> //   Torus       face votes | a z R c | sense height r
> //   Line        face | A d t0 t1 N
> //   Circle      face | a z R c height NR NZ | n0 V0 n1 V1 (only with a flag kArc...)
> //   Point       face | V N
> //   Redo, Dark  face | lo hi
> //   Patch       face tree | lo hi
> // An edge on any other curve is a chain of short Line and Circle entries that stay within a proven
> // distance of it (short_arc() in bezier.h). Where two of them meet, each also answers for points
> // past its end (kPastStart, kPastEnd), so that the chain has no gaps. In the list of a brick such
> // an entry has no normal: it gives a distance and does not tell the side. In the votes of a face
> // its normal is that of its middle, so it counts only when it speaks clearly (kLoose).
> //
> // `votes` is the number of words the face's votes take up. With any, they follow the numbers of the
> // face: tauA tauB Q, then one entry per piece of the boundary, without the face word. Q is the foot
> // of the brick's centre, and the pieces are written relative to it.
> #pragma once
>
> #include <cmath>
> #include <cstdint>
> #include <cstring>
>
> #include "fieldgeom/brep/brick_patch.h"
>
> namespace fg::brep::brick {
>
> enum Kind : std::uint32_t {
>   kPlane = 1,
>   kCylinder,
>   kSphere,
>   kCone,
>   kTorus,
>   kLine,
>   kCircle,
>   kPoint,
>   kRedo,  // a box with something in it that float32 cannot answer: near it the point is redone
>   kDark,  // a box around a face that nobody can evaluate: near it nothing is known
>   kPatch  // a part of a freeform face (brick_patch.h)
> };
> enum Flag : std::uint32_t {
>   kDirect = 1,    // the axis is close: subtract the radius directly
>   kArcMinor = 2,  // Circle: an arc of less than half a turn
>   kArcHalf = 4,   // half a turn
>   kArcMajor = 6,  // more
>   kArcMask = 6,
>   kPastStart = 8,
>   kPastEnd = 16,
>   kLoose = 32
> };
> // How far the normal of a loose entry may be off, as a part of its length 1.
> constexpr float kLooseBy = 0.3F;
>
> // What a brick says about the sign. Open: the surface may pass through it.
> // AllRedo: the brick has no list, `first` is the reason and `count` the level of the octree.
> enum Side : std::uint32_t { kOpen = 0, kOutside = 1, kInside = 2, kAllRedo = 3 };
> enum Reason : std::uint32_t { kTooLong = 1, kTooCoarse = 2 };  // the list, the arithmetic
>
> struct Cell {
>   double x, y, z;       // the centre
>   std::uint32_t first;  // where its list starts, in words
>   std::uint32_t count;  // how many entries it has
>   std::uint32_t side;
>   float error;  // no feature's distance is off by more than this
> };
>
> enum State : std::uint32_t { kCertified = 0, kUnknown = 1, kAskReference = 2, kSideOpen = 3 };
> // Why a point is left to the reference.
> enum Why : std::uint32_t {
>   kOutsideCube = 0,
>   kNoList,      // its brick has none
>   kNothing,     // nothing in the list answers
>   kDarkNear,    // a face that is not evaluated is about as near as the nearest one
>   kBoxNear,     // something float32 cannot answer is
>   kTrimUnsure,  // whether the foot on a face is inside the face cannot be told, and the face is
>                 // near
>   kNoSide,      // the nearest things do not agree on the side
>   kTogether,    // several solids are near, and together they do not settle it (brick_scene.h)
>   kWhys
> };
> // SideOpen: only between evaluate() and settle_side().
> struct Answer {
>   // Certified: the signed distance. Else: no surface is nearer than this, on either side, and g is
>   // the way off the nearest thing.
>   float value = 0.0F;
>   float bound = 0.0F;  // of the arithmetic. The gaps of the file come on top
>   float gx = 0.0F, gy = 0.0F, gz = 0.0F;
>   std::uint32_t face = 0;  // the nearest face. With kAskReference: a Why
>   std::uint32_t state = kAskReference;
>   std::uint32_t solid = 0;  // whose face it is, when there are several (brick_scene.h)
> };
>
> // The octree: `grid` is its level kGridLevel laid out flat. An entry with the top bit set is a
> // cell, any other is the position in `nodes` of eight more entries.
> inline constexpr std::uint32_t kLeafBit = 0x80000000U;
> inline constexpr int kLevels = 20;  // a coordinate is a whole number below 2^kLevels
> struct Fine;                        // brick_fine.h
> struct View {
>   const std::uint32_t* grid;
>   const std::uint32_t* nodes;
>   const Cell* cells;
>   const float* words;
>   double x, y, z;  // the low corner of the whole cube
>   double scale;    // 2^kLevels over its side
>   int grid_level;
>   float allow;       // how much a decision beside a boundary may add to an error, in mm
>   float slack;       // how far off the file's own gaps may make a distance, in mm
>   const Fine* fine;  // for a second look in float64. Null: there is none
>   Patches patches;   // the pieces of the freeform faces
> };
>
> // Where a point is in the frame of an axis: r points from the axis to it, rho is the length of r
> // and m is rho minus the radius. `a` is r at the centre of the brick.
> struct Radial {
>   V3 r;
>   float rho, m, up;
> };
> FG_HD Radial finish_radial(V3 a, V3 flat, float radius, float c, bool direct) {
>   Radial o;
>   o.r = a + flat;
>   o.rho = norm(o.r);
>   o.m = direct ? o.rho - radius
>                : c + (2.0F * dot(a, flat) + dot(flat, flat)) / (o.rho + (radius + c));
>   o.up = 0.0F;
>   return o;
> }
> FG_HD Radial radial(const float* v, V3 p, bool direct) {  // v: a z R c
>   const V3 z = v3(v + 3);
>   const float up = dot(z, p);
>   Radial o = finish_radial(v3(v), p - up * z, v[6], v[7], direct);
>   o.up = up;
>   return o;
> }
> FG_HD V3 unit_of(const Radial& o) {
>   return o.rho > 0.0F ? (1.0F / o.rho) * o.r : V3{1.0F, 0.0F, 0.0F};
> }
>
> // What one edge, corner or box says about a point: the way from its nearest point to the point,
> // and how far that way goes along the stored normal.
> struct Near {
>   V3 y;
>   float dist;  // kFar: the nearest point of the curve is not on the edge
>   float w;
> };
>
> // Takes away what the normal of a loose entry may be off.
> FG_HD Near loosened(std::uint32_t flags, Near o) {
>   if ((flags & kLoose) != 0U) {
>     const float by = kLooseBy * o.dist;
>     o.w = o.w > by ? o.w - by : (o.w < -by ? o.w + by : 0.0F);
>   }
>   return o;
> }
>
> FG_HD int size_of(std::uint32_t head) {
>   switch (head & 15U) {
>     case kLine:
>       return 11;
>     case kCircle:
>       return (((head >> 4) & kArcMask) != 0U) ? 23 : 11;
>     default:
>       return 6;  // Point, Redo, Dark
>   }
> }
>
> // How far x is outside lo..hi, with its sign.
> FG_HD float past(float x, float lo, float hi) { return x < lo ? x - lo : (x > hi ? x - hi : 0.0F); }
>
> FG_HD Near nearby(std::uint32_t head, const float* v, V3 p) {
>   Near o;
>   o.y = {0.0F, 0.0F, 0.0F};
>   o.dist = kFar;
>   o.w = 0.0F;
>   const std::uint32_t kind = head & 15U;
>   const std::uint32_t flags = head >> 4;
>   if (kind == kLine) {
>     const V3 x = p - v3(v);
>     const V3 d = v3(v + 3);
>     float s = dot(d, x);
>     if (s < v[6]) {
>       if ((flags & kPastStart) == 0U) {
>         return o;
>       }
>       s = v[6];
>     } else if (s > v[7]) {
>       if ((flags & kPastEnd) == 0U) {
>         return o;
>       }
>       s = v[7];
>     }
>     o.y = x - s * d;
>     o.dist = norm(o.y);
>     o.w = dot(o.y, v3(v + 8));
>   } else if (kind == kCircle) {
>     const V3 z = v3(v + 3);
>     const std::uint32_t arc = flags & kArcMask;
>     if (arc != 0U) {
>       // Each end cuts space with the plane through it and the axis.
>       const V3 y0 = p - v3(v + 14);
>       const V3 y1 = p - v3(v + 20);
>       const bool a = dot(y0, v3(v + 11)) >= 0.0F;
>       const bool b = dot(y1, v3(v + 17)) >= 0.0F;
>       if (!(arc == kArcMinor ? a && b : (arc == kArcHalf ? a : a || b))) {
>         const float s0 = dot(y0, y0);
>         const float s1 = dot(y1, y1);
>         const bool first = s0 <= s1;
>         if ((flags & (first ? kPastStart : kPastEnd)) == 0U) {
>           return o;
>         }
>         // From the axis to that end.
>         const V3 out = first ? cross(v3(v + 11), z) : cross(z, v3(v + 17));
>         o.y = first ? y0 : y1;
>         o.dist = root(first ? s0 : s1);
>         o.w = v[9] * dot(o.y, out) + v[10] * dot(o.y, z);
>         return loosened(flags, o);
>       }
>     }
>     const Radial c = radial(v, p, (flags & kDirect) != 0U);
>     const float h = v[8] + c.up;
>     o.y = c.m * unit_of(c) + h * z;
>     o.dist = root(c.m * c.m + h * h);
>     o.w = v[9] * c.m + v[10] * h;
>   } else if (kind == kPoint) {
>     o.y = p - v3(v);
>     o.dist = norm(o.y);
>     o.w = dot(o.y, v3(v + 3));
>   } else {
>     o.y = {past(p.x, v[0], v[3]), past(p.y, v[1], v[4]), past(p.z, v[2], v[5])};
>     o.dist = norm(o.y);
>   }
>   return loosened(flags, o);
> }
>
> // The foot of a point on the whole surface of a face.
> struct FootF {
>   float s;        // the signed distance to the surface, positive outside the solid
>   V3 n;           // the unit normal of the surface's own side
>   float off;      // the distance along n
>   float sense;    // +1: n points out of the solid. -1: into it
>   float stretch;  // how much a small error across an axis grows on the way to the surface
>   bool valid;
> };
>
> FG_HD int size_of_face(std::uint32_t kind) {
>   switch (kind) {
>     case kPlane:
>       return 4;
>     case kCylinder:
>       return 9;
>     case kSphere:
>       return 6;
>     case kCone:
>       return 13;
>     default:
>       return 11;
>   }
> }
>
> FG_HD FootF foot_of(std::uint32_t head, const float* v, V3 p) {
>   const std::uint32_t kind = head & 15U;
>   const bool direct = ((head >> 4) & kDirect) != 0U;
>   FootF o;
>   o.stretch = 0.0F;
>   o.valid = true;
>   if (kind == kPlane) {
>     o.n = v3(v);
>     o.off = dot(o.n, p) + v[3];
>     o.sense = 1.0F;
>     o.s = o.off;
>     return o;
>   }
>   if (kind == kSphere) {
>     const Radial c = finish_radial(v3(v), p, v[3], v[4], direct);
>     o.n = unit_of(c);
>     o.off = c.m;
>     o.sense = v[5];
>     o.s = v[5] * c.m;
>     o.stretch = c.rho > 0.0F ? v[3] / c.rho : kFar;
>     return o;
>   }
>   const Radial c = radial(v, p, direct);
>   const V3 z = v3(v + 3);
>   const V3 u = unit_of(c);
>   if (kind == kCylinder) {
>     o.n = u;
>     o.off = c.m;
>     o.stretch = c.rho > 0.0F ? v[6] / c.rho : kFar;
>   } else if (kind == kCone) {
>     // m is the change of rho since the centre of the brick.
>     o.off = v[9] + (v[11] * c.m - v[12] * c.up);
>     o.valid = v[10] + (v[12] * c.m + v[11] * c.up) > 0.0F;
>     o.n = v[11] * u - v[12] * z;
>     o.stretch = c.rho > 0.0F ? 1.0F + size(o.off) / c.rho : kFar;
>   } else {
>     const float h = v[9] + c.up;
>     const float t = root(c.m * c.m + h * h);
>     o.n = t > 0.0F ? (c.m / t) * u + (h / t) * z : u;
>     o.off = t - v[10];
>     o.stretch = c.rho > 0.0F && t > 0.0F ? (v[6] + v[10]) / c.rho + v[10] / t : kFar;
>   }
>   o.sense = v[8];
>   o.s = v[8] * o.off;
>   return o;
> }
>
> enum Vote : int { kOut = 0, kIn = 1, kBeside = 2, kUnsure = 3 };
>
> // Is the foot point inside the face? The boundary point nearest to it tells: between the two lies
> // no other piece of the boundary, so the foot is on the side of the edge that it is seen from.
> // (The same argument as side_by_nearest() in face_set_build.cpp. On each of the five surfaces the
> // points within a given straight distance of a point are in one piece.) Pieces that are equally
> // near within the arithmetic must agree. Where they do not, the foot is either so close to the
> // boundary that both answers give the same distance (kBeside), or the point is redone.
> FG_HD int vote(std::uint32_t head, const float* v, V3 p, const FootF& f, float allow) {
>   const float tau = v[0] + v[1] * f.stretch;
>   const V3 q = (p - f.off * f.n) - v3(v + 2);
>   float in = kFar;
>   float out = kFar;
>   float best = kFar;
>   V3 way{0.0F, 0.0F, 0.0F};
>   v += 5;
>   for (std::uint32_t i = head >> 16; i > 0; --i) {
>     const std::uint32_t h = word(v);
>     const Near n = nearby(h, v + 1, q);
>     if (!(n.w < -tau)) {
>       in = smaller(in, n.dist);
>     }
>     if (!(n.w > tau)) {
>       out = smaller(out, n.dist);
>     }
>     if (n.dist < best) {
>       best = n.dist;
>       way = (h & 15U) == kRedo ? V3{kFar, 0.0F, 0.0F} : n.y;
>     }
>     v += 1 + size_of(h);
>   }
>   if (in + 2.0F * tau < out) {
>     return kIn;
>   }
>   if (out + 2.0F * tau < in) {
>     return kOut;
>   }
>   // From p to that boundary point, against the way to the foot.
>   return norm(f.off * f.n + way) - size(f.off) <= allow ? kBeside : kUnsure;
> }
>
> // The unit vector along g. Zero when g is.
> FG_HD V3 along(V3 g) {
>   const float length = norm(g);
>   return length > 0.0F ? (1.0F / length) * g : V3{0.0F, 0.0F, 0.0F};
> }
>
> // Who is asked about a face whose trim float32 cannot decide: nobody.
> struct NoVote {
>   FG_HD int operator()(std::uint32_t) const { return kUnsure; }
> };
>
> // Whether a part is a freeform face's. kPatches here and below is false only for solids without
> // any: the GPU's code is faster without what those need, so it is there once with and once without.
> template <bool kPatches>
> FG_HD bool is_patch(std::uint32_t kind) {
>   if constexpr (kPatches) {
>     return kind == kPatch;
>   } else {
>     return false;
>   }
> }
>
> template <bool kPatches = true, class Ask = NoVote>
> FG_HD Answer evaluate(const View& view, const Cell& cell, V3 p, const Ask& ask = {}) {
>   const float allow = view.allow;
>   const float slack = view.slack;
>   Answer o;
>   if (cell.side == kAllRedo) {
>     o.face = kNoList;
>     return o;
>   }
>   const float error = cell.error;
>   float plus = kFar;   // the nearest feature that says outside
>   float minus = kFar;  // and the nearest that says inside
>   float best = kFar;
>   float unsure = kFar;  // the nearest face whose trim float32 cannot decide
>   float boxed = kFar;   // the nearest box with something in it that float32 cannot answer
>   float dark = kFar;    // the nearest face that is not evaluated
>   float open = kFar;    // the nearest of those three kinds, and the way off it
>   V3 off_open{0.0F, 0.0F, 0.0F};
>   std::uint32_t nearest = 0;
>   float extra = 0.0F;
>   int tries = kMostTries;
>   V3 g{0.0F, 0.0F, 1.0F};
>   V3 normal{0.0F, 0.0F, 1.0F};
>   const float* v = view.words + cell.first;
>   for (std::uint32_t i = 0; i < cell.count; ++i) {
>     const std::uint32_t head = word(v);
>     const std::uint32_t kind = head & 15U;
>     const std::uint32_t face = word(v + 1);
>     float dist;
>     float w;
>     float sure;  // how large w must be to be believed
>     V3 y;
>     V3 up;
>     if (kind <= kTorus) {
>       const std::uint32_t voting = word(v + 2);
>       const float* numbers = v + 3;
>       const float* votes = numbers + size_of_face(kind);
>       v = votes + voting;
>       const FootF f = foot_of(head, numbers, p);
>       dist = size(f.off);
>       if (!f.valid || dist > best + 8.0F * error + allow) {
>         continue;
>       }
>       if (voting != 0U) {
>         int told = vote(head, votes, p, f, allow);
>         told = told == kUnsure ? ask(face) : told;
>         if (told == kOut) {
>           continue;
>         }
>         if (told == kUnsure) {
>           unsure = smaller(unsure, dist);
>           if (dist < open) {
>             open = dist;
>             off_open = f.off * f.n;
>           }
>           continue;
>         }
>         extra = told == kBeside ? allow : extra;
>       }
>       w = f.s;
>       sure = error;
>       y = f.off * f.n;
>       up = f.sense * f.n;
>     } else if (is_patch<kPatches>(kind)) {
>       const std::uint32_t tree = word(v + 2);
>       const V3 off{past(p.x, v[3], v[6]), past(p.y, v[4], v[7]), past(p.z, v[5], v[8])};
>       v += 9;
>       const auto limit = [&] { return best + 8.0F * error + allow; };
>       if (norm(off) > limit()) {
>         continue;
>       }
>       const auto see = [&](const PatchFootF& f) {
>         if (f.told == kNotHere) {
>           return;
>         }
>         if (f.told == kEdgeOpen || f.told == kOpenPiece) {
>           float& least = f.told == kEdgeOpen ? unsure : boxed;
>           least = smaller(least, f.low);
>           if (f.low < open) {
>             open = f.low;
>             off_open = f.y;
>           }
>           return;
>         }
>         extra = f.told == kAtEdge ? allow : extra;
>         const float along_n = dot(f.y, f.n);
>         const float sure_n = error + 0.001F * f.far;
>         if (!(along_n < -sure_n)) {
>           plus = smaller(plus, f.far);
>         }
>         if (!(along_n > sure_n)) {
>           minus = smaller(minus, f.far);
>         }
>         if (f.far < best) {
>           best = f.far;
>           nearest = face;
>           g = f.y;
>           normal = f.n;
>         }
>       };
>       if (!each_piece(view.patches, tree, cell.x, cell.y, cell.z, p, allow, tries, limit, see)) {
>         boxed = smaller(boxed, norm(off));
>         if (norm(off) < open) {
>           open = norm(off);
>           off_open = off;
>         }
>       }
>       continue;
>     } else {
>       const Near n = nearby(head, v + 2, p);
>       v += 2 + size_of(head);
>       if (kind == kRedo || kind == kDark) {
>         float& least = kind == kRedo ? boxed : dark;
>         least = smaller(least, n.dist);
>         if (n.dist < open) {
>           open = n.dist;
>           off_open = n.y;
>         }
>         continue;
>       }
>       dist = n.dist;
>       w = n.w;
>       sure = error + 0.001F * dist;
>       y = n.y;
>       up = n.y;
>     }
>     if (!(w < -sure)) {
>       plus = smaller(plus, dist);
>     }
>     if (!(w > sure)) {
>       minus = smaller(minus, dist);
>     }
>     if (dist < best) {
>       best = dist;
>       nearest = face;
>       g = y;
>       normal = up;
>     }
>   }
>   const float band = 4.0F * error + extra;
>   // What is known in any case.
>   if (smaller(open, best) < kFar) {
>     const V3 way = along(open < best ? off_open : g);
>     o.value = larger(smaller(open, best) - error - extra, 0.0F);
>     o.gx = way.x;
>     o.gy = way.y;
>     o.gz = way.z;
>   }
>   bool tie = false;
>   if (dark < kFar) {
>     // A face that is not evaluated may be the nearest one. The reference then promises nothing.
>     const float limit = smaller(best, smaller(unsure, boxed)) + slack;
>     if (dark + band < limit) {
>       o.state = kUnknown;
>       return o;
>     }
>     // Too close to that limit to tell. A box often touches the faces beside it, and then the two
>     // are as near as each other. The distance is right all the same. The side is not certain.
>     tie = dark <= limit + band;
>     if (tie && dark + allow < best) {
>       o.face = kDarkNear;
>       return o;
>     }
>   }
>   if (!(best < kFar) || smaller(unsure, boxed) <= best + band) {
>     o.face = boxed <= unsure ? (boxed < kFar ? kBoxNear : kNothing) : kTrimUnsure;
>     return o;
>   }
>   extra = tie ? larger(extra, allow) : extra;
>   o.face = nearest;
>   o.bound = error + extra;
>   float sign = 1.0F;
>   if (cell.side != kOpen) {
>     sign = cell.side == kInside ? -1.0F : 1.0F;
>   } else if (!tie && plus + band < minus) {
>     sign = 1.0F;
>   } else if (!tie && minus + band < plus) {
>     sign = -1.0F;
>   } else if (best <= allow) {
>     // On the surface as far as float32 can tell: either side, with a bound that holds both.
>     sign = plus <= minus ? 1.0F : -1.0F;
>     o.bound = o.bound + 2.0F * best;
>   } else {
>     // The distance is known, and the way off the nearest feature: settle_side() goes on from here.
>     g = along(g);
>     o.value = best;
>     o.gx = g.x;
>     o.gy = g.y;
>     o.gz = g.z;
>     o.state = kSideOpen;
>     return o;
>   }
>   o.value = sign * best;
>   const float length = norm(g);
>   if (length > 8.0F * error) {
>     g = (sign / length) * g;
>   } else {
>     const float l = norm(normal);
>     g = l > 0.0F ? (1.0F / l) * normal : V3{0.0F, 0.0F, 1.0F};
>   }
>   o.gx = g.x;
>   o.gy = g.y;
>   o.gz = g.z;
>   o.state = kCertified;
>   return o;
> }
>
> // The brick at a place given in whole steps of the finest level, as its place in View::cells.
> FG_HD std::uint32_t cell_of(const View& view, std::uint32_t ix, std::uint32_t iy,
>                             std::uint32_t iz) {
>   int shift = kLevels - view.grid_level;
>   std::uint32_t at =
>       view.grid[(((iz >> shift) << view.grid_level | (iy >> shift)) << view.grid_level) |
>                 (ix >> shift)];
>   while ((at & kLeafBit) == 0U) {
>     --shift;
>     at = view.nodes[at +
>                     (((iz >> shift) & 1U) << 2 | ((iy >> shift) & 1U) << 1 | ((ix >> shift) & 1U))];
>   }
>   return at & ~kLeafBit;
> }
>
> // The brick a point of the world is in. kNoCell outside the cube.
> inline constexpr std::uint32_t kNoCell = 0xFFFFFFFFU;
> FG_HD std::uint32_t cell_at(const View& view, double px, double py, double pz) {
>   const double fx = (px - view.x) * view.scale;
>   const double fy = (py - view.y) * view.scale;
>   const double fz = (pz - view.z) * view.scale;
>   const double top = static_cast<double>(1U << kLevels);
>   if (!(fx >= 0.0 && fy >= 0.0 && fz >= 0.0 && fx < top && fy < top && fz < top)) {
>     return kNoCell;
>   }
>   return cell_of(view, static_cast<std::uint32_t>(fx), static_cast<std::uint32_t>(fy),
>                  static_cast<std::uint32_t>(fz));
> }
>
> // The side of a point that could not tell it: 1 outside, -1 inside, 0 not found. No surface is
> // nearer than `at` says, so every point less far away is on the same side. The walk goes away from
> // the nearest feature, always inside that ball, until it comes to a point that can tell. It keeps
> // clear of the surface by more than the gaps of the file, through which it could slip. Outside the
> // cube it is outside the solid.
> template <bool kPatches = true>
> FG_HD float side_of(const View& view, double px, double py, double pz, Answer at) {
>   constexpr int kHops = 12;
>   for (int hop = 0; hop < kHops; ++hop) {
>     const float far = 0.9F * (at.value - at.bound) - 1.5F * view.slack;
>     if (!(far > 0.0F)) {
>       return 0.0F;
>     }
>     px += static_cast<double>(far * at.gx);
>     py += static_cast<double>(far * at.gy);
>     pz += static_cast<double>(far * at.gz);
>     const std::uint32_t index = cell_at(view, px, py, pz);
>     if (index == kNoCell) {
>       return 1.0F;
>     }
>     const Cell& cell = view.cells[index];
>     const V3 p{static_cast<float>(px - cell.x), static_cast<float>(py - cell.y),
>                static_cast<float>(pz - cell.z)};
>     at = evaluate<kPatches>(view, cell, p);
>     if (at.state == kCertified) {
>       return !(size(at.value) > at.bound + view.slack) ? 0.0F : (at.value > 0.0F ? 1.0F : -1.0F);
>     }
>   }
>   return 0.0F;
> }
>
> template <bool kPatches = true>
> FG_HD Answer settle_side(const View& view, double px, double py, double pz, const Answer& from) {
>   Answer o = from;
>   const float side = side_of<kPatches>(view, px, py, pz, from);
>   if (side == 0.0F) {
>     o.state = kAskReference;
>     o.face = kNoSide;
>     o.value = larger(from.value - from.bound, 0.0F);
>     o.bound = 0.0F;
>     return o;
>   }
>   o.state = kCertified;
>   o.value = side * from.value;
>   o.gx = side * from.gx;
>   o.gy = side * from.gy;
>   o.gz = side * from.gz;
>   return o;
> }
>
> // The answer at a point of the world. Outside the cube the reference is asked.
> template <bool kPatches = true>
> FG_HD Answer lookup(const View& view, double px, double py, double pz) {
>   const std::uint32_t at = cell_at(view, px, py, pz);
>   if (at == kNoCell) {
>     return Answer{};
>   }
>   const Cell& cell = view.cells[at];
>   const V3 p{static_cast<float>(px - cell.x), static_cast<float>(py - cell.y),
>              static_cast<float>(pz - cell.z)};
>   const Answer o = evaluate<kPatches>(view, cell, p);
>   return o.state == kSideOpen ? settle_side<kPatches>(view, px, py, pz, o) : o;
> }
>
> }  // namespace fg::brep::brick
> ```
<!-- context:end -->

## Connections
- [[Answer]] - `contains` [EXTRACTED]
- [[Cell]] - `contains` [EXTRACTED]
- [[Fine_1]] - `contains` [EXTRACTED]
- [[Flag]] - `contains` [EXTRACTED]
- [[FootF]] - `contains` [EXTRACTED]
- [[Kind_3]] - `contains` [EXTRACTED]
- [[Near]] - `contains` [EXTRACTED]
- [[NoVote]] - `contains` [EXTRACTED]
- [[Radial]] - `contains` [EXTRACTED]
- [[Reason]] - `contains` [EXTRACTED]
- [[Side_4]] - `contains` [EXTRACTED]
- [[State_1]] - `contains` [EXTRACTED]
- [[View]] - `contains` [EXTRACTED]
- [[Vote]] - `contains` [EXTRACTED]
- [[Why]] - `contains` [EXTRACTED]
- [[along()_2]] - `contains` [EXTRACTED]
- [[brick_fine.h]] - `imports` [EXTRACTED]
- [[brick_parts.h]] - `imports` [EXTRACTED]
- [[brick_patch.h]] - `imports` [EXTRACTED]
- [[brick_scene.h]] - `imports` [EXTRACTED]
- [[brick_score.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[evaluate()_5]] - `contains` [EXTRACTED]
- [[face_set_test.cpp]] - `imports` [EXTRACTED]
- [[finish_radial()]] - `contains` [EXTRACTED]
- [[foot_of()]] - `contains` [EXTRACTED]
- [[is_patch()]] - `contains` [EXTRACTED]
- [[lookup()_1]] - `contains` [EXTRACTED]
- [[loosened()]] - `contains` [EXTRACTED]
- [[nearby()]] - `contains` [EXTRACTED]
- [[past()]] - `contains` [EXTRACTED]
- [[radial()_1]] - `contains` [EXTRACTED]
- [[real_files_test.cpp]] - `imports` [EXTRACTED]
- [[settle_side()]] - `contains` [EXTRACTED]
- [[side_of()_1]] - `contains` [EXTRACTED]
- [[size_of()_1]] - `contains` [EXTRACTED]
- [[size_of_face()]] - `contains` [EXTRACTED]
- [[stduint32_t cell_at()]] - `contains` [EXTRACTED]
- [[stduint32_t cell_of()]] - `contains` [EXTRACTED]
- [[unit_of()]] - `contains` [EXTRACTED]
- [[vote()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86