---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 60"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# brick_patch.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/brick_patch.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h) · 414 lines

Recent commits:

- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The freeform faces of a solid for the bricks: small pieces, all of one kind. A piece is a
// polynomial of degree 3 in each of its two parameters, in a frame of its own, that stays within a
// proven distance of the face (src/brep/patch_pieces.cpp makes them). Compiled for the processor
// and for the graphics card, with the same bits on both, like brick_kernel.h.
//
// The nearest place of a piece is found with Newton's steps. That there is no nearer one is proven
// with the second derivatives of half the squared distance: the piece knows how much they can
// change over it. Where they stay positive there is one low point. Where they do not, as near the
// centre of a curved face, what they can take off is bounded, and the point is left to the
// reference unless that is nothing to speak of.
```

> [!abstract]- Full source (414 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The freeform faces of a solid for the bricks: small pieces, all of one kind. A piece is a
> // polynomial of degree 3 in each of its two parameters, in a frame of its own, that stays within a
> // proven distance of the face (src/brep/patch_pieces.cpp makes them). Compiled for the processor
> // and for the graphics card, with the same bits on both, like brick_kernel.h.
> //
> // The nearest place of a piece is found with Newton's steps. That there is no nearer one is proven
> // with the second derivatives of half the squared distance: the piece knows how much they can
> // change over it. Where they stay positive there is one low point. Where they do not, as near the
> // centre of a curved face, what they can take off is bounded, and the point is left to the
> // reference unless that is nothing to speak of.
> #pragma once
>
> #include <cstdint>
>
> #include "fieldgeom/brep/brick_math.h"
>
> namespace fg::brep::brick {
>
> inline constexpr std::uint32_t kNoTrim = 0xFFFFFFFFU;
>
> // The place at (s, t), both from -0.5 to 0.5, is x, y, z plus the sum of c[4 i + j] s^i t^j.
> struct Piece {
>   double x, y, z;
>   V3 c[16];
>   float uv[4];  // the parameters at s = t = 0, and how they change with s and with t
>   // How much the second derivatives of half the squared distance (ss, st and tt) can differ between
>   // two places, for a point on the piece itself. What a point farther off adds is worked out for
>   // each point, and `loss` is what rounding does to that, times the distance.
>   float vary[3];
>   float loss[3];
>   float stretch;       // a step of 1 in the plane of the parameters is at most this long
>   float sense;         // +1: the cross product of the derivatives points out of the solid
>   std::uint32_t root;  // in Patches::nodes. kNoTrim: all of the piece is inside the face
>   std::uint32_t ends;  // where the surface ends at a side of the piece: first and last s and t, as
>                        // bits 0 to 3
> };
>
> // The boundary of a face in the plane of its parameters, which are written in millimetres from the
> // middle of the face: straight bits, the face on their left, and boxes around them.
> struct TrimSide {
>   float a[2], b[2];
>   float band;  // the true boundary is within this of it
>   std::uint32_t before, after;
> };
> struct TrimNode {
>   float lo[2], hi[2];
>   float band;              // the widest of the sides below it
>   std::uint32_t child[2];  // kNoTrim: a leaf
>   std::uint32_t first, count;
> };
>
> // The pieces of a face are the leaves of a tree of boxes. A cell lists a few places of that tree.
> struct PieceNode {
>   V3 lo[2], hi[2];         // the boxes of its two children, about Patches::x, y, z
>   std::uint32_t child[2];  // with kIsPiece: a piece
> };
> inline constexpr std::uint32_t kIsPiece = 0x80000000U;
>
> struct Patches {
>   const Piece* pieces;
>   const PieceNode* tree;
>   const TrimSide* sides;
>   const TrimNode* nodes;
>   double x, y, z;
>   float rough;  // what float32 may be off about a box
> };
>
> // How much nearer than the place found a piece may be. It is part of what the cell allows for.
> constexpr float kPatchSlope = 2e-5F;
>
> // How many pieces are looked at for a point. While the bricks are built: to tell whether a part of
> // a face is near a cell, and to find a place of it.
> constexpr int kMostTries = 256;
> constexpr int kTriesToTell = 64;
> constexpr int kTriesToFind = 8;
>
> enum Told : int {
>   kNotHere = 0,   // the nearest place is outside the face: an edge is nearer
>   kHere = 1,      // it is inside
>   kAtEdge = 2,    // it is so close to the boundary that an edge is as near
>   kEdgeOpen = 3,  // it is close to the boundary, and it matters
>   kOpenPiece = 4  // not proven to be the nearest
> };
> struct PatchFootF {
>   V3 y;       // from the nearest place to the point
>   V3 n;       // the unit normal there that points out of the solid, or zero
>   float far;  // the distance
>   float low;  // no place of the piece is nearer than this
>   int told;
> };
>
> FG_HD float cross2(const float* a, const float* b, const float* p) {
>   return (b[0] - a[0]) * (p[1] - a[1]) - (b[1] - a[1]) * (p[0] - a[0]);
> }
>
> // Is the place at p inside the face? As PatchFace::inside (patch_trim.cpp). kEdgeOpen: too close to
> // the boundary to tell. The boundary passes within `near` of p.
> FG_HD int inside_trim(const Patches& all, std::uint32_t root_node, const float* p, float& near) {
>   const auto away = [p](const TrimNode& n) {
>     const float x = larger(larger(n.lo[0] - p[0], p[0] - n.hi[0]), 0.0F);
>     const float y = larger(larger(n.lo[1] - p[1], p[1] - n.hi[1]), 0.0F);
>     return root(x * x + y * y) * 0.999999F;
>   };
>   float best = kFar;
>   std::uint32_t which = kNoTrim;
>   float part = 0.0F;
>   std::uint32_t stack[32];
>   int depth = 0;
>   stack[depth++] = root_node;
>   while (depth > 0) {
>     const TrimNode& node = all.nodes[stack[--depth]];
>     if (away(node) > larger(best, node.band)) {
>       continue;
>     }
>     if (node.child[0] != kNoTrim) {
>       const bool left = away(all.nodes[node.child[0]]) <= away(all.nodes[node.child[1]]);
>       stack[depth++] = node.child[left ? 1 : 0];
>       stack[depth++] = node.child[left ? 0 : 1];
>       continue;
>     }
>     for (std::uint32_t i = node.first; i < node.first + node.count; ++i) {
>       const TrimSide& e = all.sides[i];
>       const float dx = e.b[0] - e.a[0];
>       const float dy = e.b[1] - e.a[1];
>       const float len2 = dx * dx + dy * dy;
>       const float run = (p[0] - e.a[0]) * dx + (p[1] - e.a[1]) * dy;
>       const float at = len2 > 0.0F ? smaller(larger(run / len2, 0.0F), 1.0F) : 0.0F;
>       const float x = p[0] - e.a[0] - at * dx;
>       const float y = p[1] - e.a[1] - at * dy;
>       const float off = root(x * x + y * y);
>       if (off <= e.band) {
>         near = 2.0F * e.band;
>         return kEdgeOpen;
>       }
>       if (off < best) {
>         best = off;
>         which = i;
>         part = at;
>       }
>     }
>   }
>   if (which == kNoTrim) {
>     near = kFar;
>     return kEdgeOpen;
>   }
>   const TrimSide& e = all.sides[which];
>   near = best + e.band;
>   const bool left = cross2(e.a, e.b, p) > 0.0F;
>   const std::uint32_t other = part <= 0.0F ? e.before : (part >= 1.0F ? e.after : kNoTrim);
>   if (other == kNoTrim) {
>     return left ? kHere : kNotHere;
>   }
>   // The nearest place is a corner. Where the boundary turns left there, the face is what lies to
>   // the left of both sides. Where it turns right, what lies to the left of either.
>   const TrimSide& o = all.sides[other];
>   const bool also = cross2(o.a, o.b, p) > 0.0F;
>   const TrimSide& in = part <= 0.0F ? o : e;
>   const TrimSide& out = part <= 0.0F ? e : o;
>   const float turn =
>       (in.b[0] - in.a[0]) * (out.b[1] - out.a[1]) - (in.b[1] - in.a[1]) * (out.b[0] - out.a[0]);
>   return (turn > 0.0F ? left && also : left || also) ? kHere : kNotHere;
> }
>
> // A place of a piece and its derivatives.
> struct PatchSpot {
>   V3 at, u, v, uu, uv, vv;
> };
> FG_HD PatchSpot spot_at(const Piece& piece, float s, float t) {
>   V3 a[4];  // the coefficients of s^i, and their first two derivatives in t
>   V3 b[4];
>   V3 d[4];
>   for (int i = 0; i < 4; ++i) {
>     const V3* c = piece.c + 4 * i;
>     a[i] = c[0] + t * (c[1] + t * (c[2] + t * c[3]));
>     b[i] = c[1] + t * (2.0F * c[2] + (3.0F * t) * c[3]);
>     d[i] = 2.0F * c[2] + (6.0F * t) * c[3];
>   }
>   PatchSpot o;
>   o.at = a[0] + s * (a[1] + s * (a[2] + s * a[3]));
>   o.u = a[1] + s * (2.0F * a[2] + (3.0F * s) * a[3]);
>   o.uu = 2.0F * a[2] + (6.0F * s) * a[3];
>   o.v = b[0] + s * (b[1] + s * (b[2] + s * b[3]));
>   o.uv = b[1] + s * (2.0F * b[2] + (3.0F * s) * b[3]);
>   o.vv = d[0] + s * (d[1] + s * (d[2] + s * d[3]));
>   return o;
> }
>
> FG_HD float in_piece(float x) { return smaller(larger(x, -0.5F), 0.5F); }
>
> // The least that x a^2 + y b^2 - 2 m |a b| can be for a = 1 and b from 0 to 1.
> FG_HD float least_form(float x, float y, float m) {
>   const float at = y > m ? m / y : 1.0F;
>   return x + (y * at - 2.0F * m) * at;
> }
>
> // p is relative to the piece's own origin. A foot farther than `reach` is of no use: it comes back
> // as kNotHere.
> FG_HD PatchFootF patch_foot(const Patches& all, const Piece& piece, V3 p, float allow,
>                             float reach) {
>   const V3* c = piece.c;
>   // Start at the foot on the tangent plane of the middle.
>   const V3 w = p - c[0];
>   const float e0 = dot(c[4], c[4]);
>   const float f0 = dot(c[4], c[1]);
>   const float g0 = dot(c[1], c[1]);
>   const float det0 = e0 * g0 - f0 * f0;
>   const float x0 = dot(w, c[4]);
>   const float y0 = dot(w, c[1]);
>   float s = det0 > 0.0F ? in_piece((x0 * g0 - y0 * f0) / det0) : 0.0F;
>   float t = det0 > 0.0F ? in_piece((y0 * e0 - x0 * f0) / det0) : 0.0F;
>   PatchSpot q = spot_at(piece, s, t);
>   V3 d = q.at - p;
>   float gu = dot(d, q.u);
>   float gv = dot(d, q.v);
>   for (int round = 0; round < 12; ++round) {
>     const float e = dot(q.u, q.u);
>     const float f = dot(q.u, q.v);
>     const float g = dot(q.v, q.v);
>     float a = e + dot(d, q.uu);
>     float m = f + dot(d, q.uv);
>     float b = g + dot(d, q.vv);
>     if (!(a > 0.0F && b > 0.0F && a * b - m * m > 1e-3F * e * g)) {
>       a = e;  // not a bowl here: go down along the tangent plane instead
>       m = f;
>       b = g;
>     }
>     // A parameter that stands at a side and wants to leave through it stays there.
>     const bool stay_u = (s <= -0.5F && gu >= 0.0F) || (s >= 0.5F && gu <= 0.0F);
>     const bool stay_v = (t <= -0.5F && gv >= 0.0F) || (t >= 0.5F && gv <= 0.0F);
>     float ds = 0.0F;
>     float dt = 0.0F;
>     if (!stay_u && !stay_v) {
>       const float det = a * b - m * m;
>       ds = (m * gv - b * gu) / det;
>       dt = (m * gu - a * gv) / det;
>       // Where the step leaves the piece, go along its side to the lowest place there.
>       const float s1 = in_piece(s + ds);
>       const float t1 = in_piece(t + dt);
>       if (s1 != s + ds) {
>         ds = s1 - s;
>         dt = -(gv + m * ds) / b;
>       } else if (t1 != t + dt) {
>         dt = t1 - t;
>         ds = -(gu + m * dt) / a;
>       }
>     } else if (!stay_u) {
>       ds = -gu / a;
>     } else if (!stay_v) {
>       dt = -gv / b;
>     }
>     const float s1 = in_piece(s + ds);
>     const float t1 = in_piece(t + dt);
>     const float moved = size(s1 - s) + size(t1 - t);
>     if (!(moved > 1e-7F)) {
>       break;
>     }
>     s = s1;
>     t = t1;
>     q = spot_at(piece, s, t);
>     d = q.at - p;
>     gu = dot(d, q.u);
>     gv = dot(d, q.v);
>     if (moved < 2e-4F) {
>       break;  // the next step would be below rounding
>     }
>   }
>   PatchFootF o;
>   o.y = -1.0F * d;
>   o.far = norm(d);
>   const V3 n = cross(q.u, q.v);
>   const float len = norm(n);
>   o.n = len > 0.0F ? (piece.sense / len) * n : V3{0.0F, 0.0F, 0.0F};
>   // The slope that is left. One that only leads out of the piece counts for nothing.
>   const bool at_u = (s <= -0.5F && gu >= 0.0F) || (s >= 0.5F && gu <= 0.0F);
>   const bool at_v = (t <= -0.5F && gv >= 0.0F) || (t >= 0.5F && gv <= 0.0F);
>   const float ru = at_u ? 0.0F : size(gu);
>   const float rv = at_v ? 0.0F : size(gv);
>   // The least the second derivatives can be anywhere on the piece, and what they can take off.
>   const auto z = [&](int i, int j) { return size(dot(d, c[4 * i + j])); };
>   const float z12 = z(1, 2);
>   const float z13 = z(1, 3);
>   const float z21 = z(2, 1);
>   const float z22 = z(2, 2);
>   const float z23 = z(2, 3);
>   const float z31 = z(3, 1);
>   const float z32 = z(3, 2);
>   const float z33 = z(3, 3);
>   const float turn_uu =
>       2.0F * z21 + z22 + 0.5F * z23 + 6.0F * z(3, 0) + 3.0F * z31 + 1.5F * z32 + 0.75F * z33;
>   const float turn_vv =
>       2.0F * z12 + z22 + 0.5F * z32 + 6.0F * z(0, 3) + 3.0F * z13 + 1.5F * z23 + 0.75F * z33;
>   const float turn_uv = 2.0F * (z12 + z21 + z22) + 1.5F * (z13 + z31 + z23 + z32) + 1.125F * z33;
>   const float a = dot(q.u, q.u) + dot(d, q.uu) - piece.vary[0] - turn_uu - o.far * piece.loss[0];
>   const float m =
>       size(dot(q.u, q.v) + dot(d, q.uv)) + piece.vary[1] + turn_uv + o.far * piece.loss[1];
>   const float b = dot(q.v, q.v) + dot(d, q.vv) - piece.vary[2] - turn_vv - o.far * piece.loss[2];
>   const bool bowl = a > 0.0F && b > 0.0F && a * b > 1.00001F * m * m;
>   // In a bowl a slope leads down to its floor and no farther. Elsewhere it may go on to the sides
>   // of the piece, and the second derivatives may take off something too.
>   float less = 0.0F;
>   if (bowl) {
>     less = (b * ru * ru + a * rv * rv + 2.0F * m * ru * rv) / (a * b - m * m);
>   } else {
>     less = 2.0F * (ru + rv) - smaller(smaller(least_form(a, b, m), least_form(b, a, m)), 0.0F);
>     // At a side of the piece the way in goes uphill. That makes up for a second derivative below
>     // zero, as for a point beyond the centre of a curved face.
>     const float up_u = 2.0F * size(gu) + smaller(a, 0.0F);
>     const float up_v = 2.0F * size(gv) + smaller(b, 0.0F);
>     if (at_u && at_v) {
>       less = smaller(less, larger(m - up_u, 0.0F) + larger(m - up_v, 0.0F));
>     } else if (at_u) {
>       less = smaller(less, larger(2.0F * m - up_u, 0.0F) +
>                                (b > rv ? rv * rv / b : 2.0F * rv - smaller(b, 0.0F)));
>     } else if (at_v) {
>       less = smaller(less, larger(2.0F * m - up_v, 0.0F) +
>                                (a > ru ? ru * ru / a : 2.0F * ru - smaller(a, 0.0F)));
>     }
>   }
>   o.low = root(larger(o.far * o.far - less, 0.0F));
>   if (o.low > reach) {
>     o.told = kNotHere;
>     return o;
>   }
>   if (!(o.far - o.low <= kPatchSlope)) {
>     o.told = kOpenPiece;
>     return o;
>   }
>   o.told = kHere;
>   if (piece.root != kNoTrim) {
>     const float at[2] = {piece.uv[0] + piece.uv[1] * s, piece.uv[2] + piece.uv[3] * t};
>     float near = 0.0F;
>     o.told = inside_trim(all, piece.root, at, near);
>     const bool end =
>         (s <= -0.5F && (piece.ends & 1U) != 0U) || (s >= 0.5F && (piece.ends & 2U) != 0U) ||
>         (t <= -0.5F && (piece.ends & 4U) != 0U) || (t >= 0.5F && (piece.ends & 8U) != 0U);
>     if (o.told == kEdgeOpen && bowl && end) {
>       o.told = kNotHere;  // the surface ends here, so this is the boundary itself
>     } else if (o.told == kEdgeOpen || (o.told == kNotHere && !bowl)) {
>       // Not in a bowl another place of the piece may be as near, and inside the face. But where the
>       // boundary is as near too, that does not matter. It passes within `by` of this place. Seen
>       // from the point it is farther away by less than that: straight above the place a step along
>       // the surface hardly counts.
>       const float by = near * piece.stretch;
>       const float e = dot(q.u, q.u);
>       const float g = dot(q.v, q.v);
>       const float bends = norm(q.uu) / e + norm(q.vv) / g + 2.0F * norm(q.uv) / root(e * g);
>       const float more = at_u || at_v ? by : by * by * (0.5F / o.far + bends);
>       o.told =
>           by <= allow || more <= allow ? kAtEdge : (o.told == kEdgeOpen ? kEdgeOpen : kOpenPiece);
>     }
>   }
>   return o;
> }
>
> // Shows `see` the nearest place on every piece below `from` that may be nearer than `limit()`,
> // inside the face or not, the nearest boxes first. The point is at (x, y, z) + p. At the centre of
> // a round face all its pieces are as near as each other. So that such a point does not take for
> // ever, no more than `tries` pieces are looked at. False: that was not enough.
> template <class Limit, class See>
> FG_HD bool each_piece(const Patches& all, std::uint32_t from, double x, double y, double z, V3 p,
>                       float allow, int& tries, const Limit& limit, const See& see) {
>   const V3 at{static_cast<float>(x - all.x) + p.x, static_cast<float>(y - all.y) + p.y,
>               static_cast<float>(z - all.z) + p.z};
>   std::uint32_t stack[32];  // a tree halves its pieces at every level
>   float when[32];
>   int depth = 0;
>   std::uint32_t now = from;
>   for (;;) {
>     bool here = true;
>     while (here && (now & kIsPiece) == 0U) {
>       const PieceNode& node = all.tree[now];
>       float away[2];
>       for (int k = 0; k < 2; ++k) {
>         const V3 lo = node.lo[k];
>         const V3 hi = node.hi[k];
>         const V3 off{larger(larger(lo.x - at.x, at.x - hi.x), 0.0F),
>                      larger(larger(lo.y - at.y, at.y - hi.y), 0.0F),
>                      larger(larger(lo.z - at.z, at.z - hi.z), 0.0F)};
>         away[k] = norm(off) - all.rough;
>       }
>       const int near = away[0] <= away[1] ? 0 : 1;
>       const float most = limit();
>       if (away[1 - near] <= most) {
>         when[depth] = away[1 - near];
>         stack[depth++] = node.child[1 - near];
>       }
>       here = away[near] <= most;
>       now = node.child[near];
>     }
>     if (here) {
>       if (--tries < 0) {
>         return false;
>       }
>       const Piece& piece = all.pieces[now & ~kIsPiece];
>       const V3 q{static_cast<float>(x - piece.x) + p.x, static_cast<float>(y - piece.y) + p.y,
>                  static_cast<float>(z - piece.z) + p.z};
>       const PatchFootF f = patch_foot(all, piece, q, allow, limit());
>       if (f.low <= limit()) {
>         see(f);
>       }
>     }
>     do {
>       --depth;
>     } while (depth >= 0 && when[depth] > limit());
>     if (depth < 0) {
>       return true;
>     }
>     now = stack[depth];
>   }
> }
>
> }  // namespace fg::brep::brick
> ```
<!-- context:end -->

## Connections
- [[PatchFootF]] - `contains` [EXTRACTED]
- [[PatchSpot]] - `contains` [EXTRACTED]
- [[Patches]] - `contains` [EXTRACTED]
- [[Piece_2]] - `contains` [EXTRACTED]
- [[PieceNode]] - `contains` [EXTRACTED]
- [[Told]] - `contains` [EXTRACTED]
- [[TrimNode]] - `contains` [EXTRACTED]
- [[TrimSide]] - `contains` [EXTRACTED]
- [[brick_kernel.h]] - `imports` [EXTRACTED]
- [[brick_math.h]] - `imports` [EXTRACTED]
- [[cross2()_1]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[each_piece()]] - `contains` [EXTRACTED]
- [[in_piece()]] - `contains` [EXTRACTED]
- [[inside_trim()]] - `contains` [EXTRACTED]
- [[least_form()]] - `contains` [EXTRACTED]
- [[patch_foot()]] - `contains` [EXTRACTED]
- [[patch_pieces.h]] - `imports` [EXTRACTED]
- [[spot_at()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_60