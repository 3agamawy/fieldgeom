---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# brick_parts.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/brick_parts.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h) · 742 lines

Recent commits:

- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-07 · `165e0bdd0` · bricks: far fewer points left over, and each says how far the surface is at least
- 2026-12-07 · `91951d363` · bricks: built level by level in small steps, on the processor or on the graphics card

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The faces, edges and corners of a solid as flat tables, and what one cell of the octree makes of
// them. Compiled for the processor and for the graphics card, with the same bits on both, like
// brick_kernel.h.
//
// Which features a cell keeps is decided in float32 (R = float), with a margin for the arithmetic
// on every comparison: a wrong number there can only keep a feature that was not needed. What is
// written into a cell is worked out in float64 (R = double). Everything is relative to the centre
// of the octree's cube.
```

> [!abstract]- Full source (742 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The faces, edges and corners of a solid as flat tables, and what one cell of the octree makes of
> // them. Compiled for the processor and for the graphics card, with the same bits on both, like
> // brick_kernel.h.
> //
> // Which features a cell keeps is decided in float32 (R = float), with a margin for the arithmetic
> // on every comparison: a wrong number there can only keep a feature that was not needed. What is
> // written into a cell is worked out in float64 (R = double). Everything is relative to the centre
> // of the octree's cube.
> #pragma once
>
> #include <cmath>
> #include <cstdint>
>
> #include "fieldgeom/brep/brick_kernel.h"
>
> namespace fg::brep::brick {
>
> FG_HD double root(double x) { return ::sqrt(x); }
>
> template <class R>
> struct P {
>   R x, y, z;
> };
> template <class R>
> FG_HD P<R> operator+(const P<R>& a, const P<R>& b) {
>   return {a.x + b.x, a.y + b.y, a.z + b.z};
> }
> template <class R>
> FG_HD P<R> operator-(const P<R>& a, const P<R>& b) {
>   return {a.x - b.x, a.y - b.y, a.z - b.z};
> }
> template <class R>
> FG_HD P<R> times(R s, const P<R>& a) {
>   return {s * a.x, s * a.y, s * a.z};
> }
> template <class R>
> FG_HD R dot(const P<R>& a, const P<R>& b) {
>   return a.x * b.x + a.y * b.y + a.z * b.z;
> }
> template <class R>
> FG_HD P<R> cross(const P<R>& a, const P<R>& b) {
>   return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
> }
> template <class R>
> FG_HD R norm(const P<R>& a) {
>   return root(dot(a, a));
> }
> template <class R>
> FG_HD R least(R a, R b) {
>   return b < a ? b : a;
> }
> template <class R>
> FG_HD R most(R a, R b) {
>   return a < b ? b : a;
> }
> template <class R>
> FG_HD R held(R v, R lo, R hi) {
>   return v < lo ? lo : (v > hi ? hi : v);
> }
> template <class R>
> FG_HD R length(R a, R b) {
>   return root(a * a + b * b);
> }
> template <class R>
> FG_HD R away(R v) {
>   return v < R(0) ? -v : v;
> }
> // Some unit vector across z.
> template <class R>
> FG_HD P<R> across(const P<R>& z) {
>   const P<R> o = away(z.x) < R(0.6) ? P<R>{R(1), R(0), R(0)} : P<R>{R(0), R(1), R(0)};
>   const P<R> v = cross(z, o);
>   return times(R(1) / norm(v), v);
> }
>
> constexpr double kUnit = 0x1p-24;  // half a step of a float at 1
> constexpr double kSame = 1e-7;     // points of one corner closer together than this are one point
> constexpr double kStray = 2e-5;    // how far a link may be off its edge
> constexpr double kHuge = 1e30;
>
> // A line, an arc, a point or a box. `kind` and `flags` are those of brick_kernel.h.
> template <class R>
> struct CurveT {
>   P<R> o;       // Line: its start. Circle: the centre. Point: the point
>   P<R> z;       // Line: its way. Circle: the axis
>   P<R> n0, v0;  // an arc's start: the plane through it and the axis, and the point
>   P<R> n1, v1;  // and its end
>   P<R> lo, hi;  // a box around it
>   R radius;
>   R len;  // of a line
>   R fat;  // a link: it and its edge are within this of the segment between its ends
>   R off;  // a link: how far its edge may be off
>   R err;  // what the arithmetic may add to a distance
>   std::uint32_t kind;
>   std::uint32_t flags;
> };
> // A curve as a face's boundary or as an entry of a cell has it.
> template <class R>
> struct UseT {
>   P<R> n;               // Line, Point: the stored normal. Circle: NR NZ
>   std::uint32_t curve;  // in PartsT::curves
>   std::uint32_t name;   // the face a cell's entry names
>   std::uint32_t by;     // a point: the curves that end there, in PartsT::ends. Patch: its tree
>   std::uint32_t by_count;
> };
> template <class R>
> struct FaceT {
>   P<R> o, z;
>   P<R> lo, hi;  // a box around it
>   R r, big;
>   R c1, s1, tip;  // a cone: r at o, the cosine and sine of its half angle, how far o is past the
>                   // plane of the tip, times c1
>   R sense;
>   R err;
>   std::uint32_t kind;
>   std::uint32_t name;
>   std::uint32_t first;  // its boundary, in PartsT::uses
>   std::uint32_t count;  // none: the face is the whole surface
> };
> template <class R>
> struct PartsT {
>   const FaceT<R>* faces;
>   const CurveT<R>* curves;
>   const UseT<R>* uses;
>   const std::uint32_t* ends;  // curve << 1 | which end
> };
>
> // A point of the solid, or of a boundary, near some place.
> template <class R>
> struct Anchors {
>   static constexpr int kMost = 4;
>   P<R> x[kMost];
>   R far[kMost];
>   R err[kMost];
>   int count;
>
>   FG_HD void offer(R distance, const P<R>& point, R error, R same) {
>     for (int i = 0; i < count; ++i) {
>       const P<R> d = x[i] - point;
>       if (dot(d, d) < same * same) {
>         return;
>       }
>     }
>     if (count == kMost) {
>       if (!(distance < far[kMost - 1])) {
>         return;
>       }
>       --count;
>     }
>     int i = count++;
>     for (; i > 0 && far[i - 1] > distance; --i) {
>       x[i] = x[i - 1];
>       far[i] = far[i - 1];
>       err[i] = err[i - 1];
>     }
>     x[i] = point;
>     far[i] = distance;
>     err[i] = error;
>   }
>   FG_HD void offer(const Anchors& o, R same) {
>     for (int i = 0; i < o.count; ++i) {
>       offer(o.far[i], o.x[i], o.err[i], same);
>     }
>   }
> };
>
> // Where a point is about an axis.
> template <class R>
> struct Axial {
>   P<R> flat;
>   R rho, up;
> };
> template <class R>
> FG_HD Axial<R> axial(const P<R>& o, const P<R>& z, const P<R>& p) {
>   Axial<R> a;
>   const P<R> d = p - o;
>   a.up = dot(d, z);
>   a.flat = d - times(a.up, z);
>   a.rho = norm(a.flat);
>   return a;
> }
>
> template <class R>
> struct FootT {
>   P<R> q;
>   R dist;
>   R rho;      // from the axis, or from the centre of a sphere
>   R stretch;  // how much an error across the axis grows on the way to the surface
>   bool ok;    // the foot is one point
> };
> template <class R>
> FG_HD FootT<R> foot(const FaceT<R>& f, const P<R>& p) {
>   FootT<R> o;
>   o.ok = true;
>   o.rho = R(0);
>   o.stretch = R(0);
>   if (f.kind == kPlane) {
>     const R up = dot(p - f.o, f.z);
>     o.q = p - times(up, f.z);
>     o.dist = away(up);
>     return o;
>   }
>   Axial<R> a;
>   if (f.kind == kSphere) {
>     a.up = R(0);
>     a.flat = p - f.o;
>     a.rho = norm(a.flat);
>   } else {
>     a = axial(f.o, f.z, p);
>   }
>   o.rho = a.rho;
>   if (!(a.rho > R(0))) {
>     o.ok = false;
>     a.flat = across(f.z);
>   }
>   const P<R> u = o.ok ? times(R(1) / a.rho, a.flat) : a.flat;
>   const R by = o.ok ? R(1) / a.rho : R(kHuge);
>   if (f.kind == kCone) {
>     const R off = (a.rho - f.r) * f.c1 - a.up * f.s1;
>     const R along = a.rho * f.s1 + a.up * f.c1 + f.tip;
>     o.stretch = R(1) + away(off) * by;
>     if (!(along > R(0))) {  // the tip is the nearest point. It has an entry of its own
>       o.ok = false;
>       o.dist = length(off, along);
>       o.q = f.o - times(f.tip / f.c1, f.z);
>       return o;
>     }
>     o.dist = away(off);
>     o.q = p - times(off, times(f.c1, u) - times(f.s1, f.z));
>     return o;
>   }
>   if (f.kind == kTorus) {
>     const R m = a.rho - f.big;
>     const R t = length(m, a.up);
>     o.ok = o.ok && t > R(0);
>     const P<R> n = t > R(0) ? times(m / t, u) + times(a.up / t, f.z) : u;
>     o.dist = away(t - f.r);
>     o.q = p - times(t - f.r, n);
>     o.stretch = (f.big + f.r) * by + (t > R(0) ? f.r / t : R(kHuge));
>     return o;
>   }
>   o.dist = away(a.rho - f.r);
>   o.q = p - times(a.rho - f.r, u);
>   o.stretch = f.r * by;
>   return o;
> }
>
> // How far the foot points of a ball of radius H about c may lie from the foot of c. `round`: they
> // may go all the way round the axis, and then this holds for any point that is one of them.
> template <class R>
> FG_HD R spread(const FaceT<R>& f, const P<R>& c, R H, bool& round) {
>   round = false;
>   if (f.kind == kPlane) {
>     return H;
>   }
>   const bool ball = f.kind == kSphere;
>   const Axial<R> a = axial(f.o, f.z, c);
>   const R rho = ball ? norm(c - f.o) : a.rho;
>   const R low = rho - H - R(2) * f.err;
>   const R along = rho * f.s1 + a.up * f.c1 + f.tip;
>   // Anywhere round the axis, and no farther along it than the points themselves.
>   const R any = H + (f.kind == kCone    ? R(2) * most(along + H, R(0)) * f.s1
>                      : f.kind == kTorus ? R(2) * (f.big + f.r)
>                                         : R(2) * f.r);
>   if (!(low > R(1e-6) * (R(1) + f.r + f.big))) {
>     round = true;
>     return any;
>   }
>   R o;
>   if (f.kind == kCone) {
>     const R off = away((rho - f.r) * f.c1 - a.up * f.s1);
>     o = H * (R(1) + (rho + off + R(2) * H) / low);
>   } else if (f.kind == kTorus) {
>     const R t = length(rho - f.big, a.up) - H - R(2) * f.err;
>     if (!(t > R(1e-6) * f.r)) {
>       round = true;
>       return any;
>     }
>     o = H * (f.r / t + (f.big + f.r) / low);
>   } else {
>     o = H * most(R(1), f.r / low);
>   }
>   return least(o * R(1.00001), any);
> }
>
> template <class R>
> struct NearT {
>   P<R> x;
>   R dist;
>   R w;
>   bool on;  // it may speak: the nearest point is between the ends, or another link goes on there
> };
> template <class R>
> FG_HD NearT<R> near_to(const CurveT<R>& k, const P<R>& n, const P<R>& p) {
>   NearT<R> o;
>   o.on = true;
>   o.w = R(0);
>   if (k.kind == kLine) {
>     R s = dot(p - k.o, k.z);
>     if (s < R(0)) {
>       s = R(0);
>       o.on = (k.flags & kPastStart) != 0U;
>     } else if (s > k.len) {
>       s = k.len;
>       o.on = (k.flags & kPastEnd) != 0U;
>     }
>     o.x = k.o + times(s, k.z);
>     const P<R> y = p - o.x;
>     o.dist = norm(y);
>     o.w = dot(y, n);
>   } else if (k.kind == kCircle) {
>     const std::uint32_t arc = k.flags & kArcMask;
>     const P<R> y0 = p - k.v0;
>     const P<R> y1 = p - k.v1;
>     const bool a = dot(y0, k.n0) >= R(0);
>     const bool b = dot(y1, k.n1) >= R(0);
>     if (arc == 0U || (arc == kArcMinor ? a && b : (arc == kArcHalf ? a : a || b))) {
>       const Axial<R> l = axial(k.o, k.z, p);
>       const P<R> u = l.rho > R(0) ? times(R(1) / l.rho, l.flat) : across(k.z);
>       o.x = k.o + times(k.radius, u);
>       o.dist = length(l.rho - k.radius, l.up);
>       o.w = n.x * (l.rho - k.radius) + n.y * l.up;
>     } else {
>       const bool first = dot(y0, y0) <= dot(y1, y1);
>       o.on = (k.flags & (first ? kPastStart : kPastEnd)) != 0U;
>       const P<R> y = first ? y0 : y1;
>       o.x = first ? k.v0 : k.v1;
>       o.dist = norm(y);
>       o.w = n.x * (dot(y, o.x - k.o) / k.radius) + n.y * dot(y, k.z);
>     }
>   } else if (k.kind == kPoint) {
>     o.x = k.o;
>     const P<R> y = p - k.o;
>     o.dist = norm(y);
>     o.w = dot(y, n);
>   } else {
>     o.x = {held(p.x, k.lo.x, k.hi.x), held(p.y, k.lo.y, k.hi.y), held(p.z, k.lo.z, k.hi.z)};
>     o.dist = norm(p - o.x);
>   }
>   if ((k.flags & kLoose) != 0U) {
>     const R by = R(kLooseBy) * o.dist;
>     o.w = o.w > by ? o.w - by : (o.w < -by ? o.w + by : R(0));
>   }
>   return o;
> }
>
> // Do points within X of c have their nearest point of the line or circle between its ends?
> enum Span { kNone = 0, kSome = 1, kWhole = 2 };
> template <class R>
> FG_HD int span(const CurveT<R>& k, const P<R>& c, R X) {
>   if ((k.flags & kLoose) != 0U || (k.kind != kLine && k.kind != kCircle)) {
>     return kSome;
>   }
>   const R far = X + k.err;
>   const std::uint32_t arc = k.flags & kArcMask;
>   if (k.kind == kCircle && arc == 0U) {
>     return kWhole;
>   }
>   const R a = k.kind == kLine ? dot(c - k.o, k.z) : dot(c - k.v0, k.n0);
>   const R b = k.kind == kLine ? k.len - a : dot(c - k.v1, k.n1);
>   if (k.kind == kLine || arc == kArcMinor) {
>     return a < -far || b < -far ? kNone : (a > far && b > far ? kWhole : kSome);
>   }
>   if (arc == kArcHalf) {
>     return a < -far ? kNone : (a > far ? kWhole : kSome);
>   }
>   return a < -far && b < -far ? kNone : (a > far || b > far ? kWhole : kSome);
> }
>
> // Is a corner never the nearest point for points within X of c, because a curve that ends there
> // goes on towards them?
> template <class R>
> FG_HD bool beaten(const PartsT<R>& parts, const UseT<R>& u, const P<R>& c, R X) {
>   for (std::uint32_t i = 0; i < u.by_count; ++i) {
>     const std::uint32_t e = parts.ends[u.by + i];
>     const CurveT<R>& k = parts.curves[e >> 1];
>     if (k.kind == kLine) {
>       const R a = dot(c - k.o, k.z);
>       if (((e & 1U) == 0U ? a : k.len - a) > X + k.err) {
>         return true;
>       }
>     } else if (span(k, c, X) == kWhole) {
>       return true;
>     }
>   }
>   return false;
> }
>
> // The eight corners of a box about c, and how far each is at most from a few points of the solid.
> // The header comment of bricks_build.cpp says why eight corners are enough.
> template <class R>
> struct Corners {
>   P<R> at[8];
>   R upper[Anchors<R>::kMost][8];
>   int anchors;
>
>   FG_HD void start(const P<R>& c, const P<R>& a, const P<R>& b, const P<R>& d) {
>     for (int k = 0; k < 8; ++k) {
>       const P<R> e = (k & 1) != 0 ? c + a : c - a;
>       const P<R> f = (k & 2) != 0 ? e + b : e - b;
>       at[k] = (k & 4) != 0 ? f + d : f - d;
>     }
>   }
>   FG_HD void start(const P<R>& c, R half) {
>     start(c, {half, R(0), R(0)}, {R(0), half, R(0)}, {R(0), R(0), half});
>   }
>   FG_HD void measure(const Anchors<R>& from) {
>     anchors = from.count;
>     for (int i = 0; i < anchors; ++i) {
>       for (int k = 0; k < 8; ++k) {
>         upper[i][k] = norm(at[k] - from.x[i]) + from.err[i];
>       }
>     }
>   }
>   FG_HD bool beats(const R (&lower)[8], R pad) const {
>     for (int i = 0; i < anchors; ++i) {
>       bool all = true;
>       for (int k = 0; k < 8 && all; ++k) {
>         all = lower[k] > upper[i][k] + pad;
>       }
>       if (all) {
>         return true;
>       }
>     }
>     return false;
>   }
>   // For everything within r of a convex set whose point nearest to c is x.
>   FG_HD bool beats(const P<R>& c, const P<R>& x, R r, R pad) const {
>     const P<R> way = c - x;
>     const R len = norm(way);
>     if (!(len > r + pad)) {
>       return false;
>     }
>     R lower[8];
>     for (int k = 0; k < 8; ++k) {
>       lower[k] = dot(way, at[k] - x) / len - r;
>     }
>     return beats(lower, pad);
>   }
>   FG_HD bool beats_box(const P<R>& c, const P<R>& lo, const P<R>& hi, R pad) const {
>     return beats(c, P<R>{held(c.x, lo.x, hi.x), held(c.y, lo.y, hi.y), held(c.z, lo.z, hi.z)}, R(0),
>                  pad);
>   }
>   // For everything within r of the circle about o.
>   FG_HD bool beats_ring(const P<R>& c, const P<R>& o, const P<R>& z, R big, R r, R pad) const {
>     const Axial<R> l = axial(o, z, c);
>     if (l.rho >= big) {
>       return beats(c, o + times(big / l.rho, l.flat), r, pad);
>     }
>     const R len = length(big - l.rho, l.up);
>     if (!(len > r + pad)) {
>       return false;
>     }
>     R lower[8];
>     for (int k = 0; k < 8; ++k) {
>       const Axial<R> p = axial(o, z, at[k]);
>       lower[k] = ((big - l.rho) * (big - p.rho) + l.up * p.up) / len - r;
>     }
>     return beats(lower, pad);
>   }
>   FG_HD bool beats(const P<R>& c, const FaceT<R>& f, const FootT<R>& q, R pad) const {
>     if (f.kind == kPlane) {
>       return beats(c, q.q, R(0), pad);
>     }
>     R lower[8];
>     if (f.kind == kTorus) {
>       const Axial<R> l = axial(f.o, f.z, c);
>       if (length(l.rho - f.big, l.up) >= f.r) {
>         return beats_ring(c, f.o, f.z, f.big, f.r, pad);
>       }
>       if (!(l.rho > pad)) {
>         return false;
>       }
>       const P<R> x = f.o + times(f.big / l.rho, l.flat);
>       for (int k = 0; k < 8; ++k) {
>         lower[k] = f.r - norm(at[k] - x);
>       }
>       return beats(lower, pad);
>     }
>     if (f.kind == kCone) {
>       const Axial<R> l = axial(f.o, f.z, c);
>       if ((l.rho - f.r) * f.c1 - l.up * f.s1 >= R(0)) {
>         return q.ok && beats(c, q.q, R(0), pad);  // the solid cone is convex
>       }
>       for (int k = 0; k < 8; ++k) {
>         const Axial<R> p = axial(f.o, f.z, at[k]);
>         lower[k] = p.up * f.s1 - (p.rho - f.r) * f.c1;
>       }
>       return beats(lower, pad);
>     }
>     if (q.rho >= f.r) {
>       return beats(c, q.q, R(0), pad);  // the solid ball or cylinder is convex
>     }
>     for (int k = 0; k < 8; ++k) {
>       lower[k] = f.r - (f.kind == kSphere ? norm(at[k] - f.o) : axial(f.o, f.z, at[k]).rho);
>     }
>     return beats(lower, pad);
>   }
>   // x: the point of the curve nearest to c.
>   FG_HD bool beats(const P<R>& c, const CurveT<R>& k, const P<R>& x, R pad) const {
>     if (k.kind == kLine || k.kind == kPoint) {
>       return beats(c, x, k.fat, pad);
>     }
>     if (k.kind == kCircle && (k.flags & kLoose) != 0U) {
>       const P<R> chord = k.v1 - k.v0;
>       const R s = held(dot(c - k.v0, chord) / dot(chord, chord), R(0), R(1));
>       return beats(c, k.v0 + times(s, chord), k.fat, pad);
>     }
>     return beats_box(c, k.lo, k.hi, pad) ||
>            (k.kind == kCircle && beats_ring(c, k.o, k.z, k.radius, R(0), pad));
>   }
> };
>
> // A box around the foot points of a cell on a face. q: the foot of its centre. X: none is farther
> // from q.
> template <class R>
> FG_HD void feet_of(const FaceT<R>& f, const Corners<R>& cell, const P<R>& q, R H, R X,
>                    Corners<R>& o) {
>   if (f.kind == kPlane) {
>     for (int k = 0; k < 8; ++k) {
>       o.at[k] = cell.at[k] - times(dot(cell.at[k] - f.o, f.z), f.z);
>     }
>     return;
>   }
>   if (f.kind == kCylinder && X < f.r) {
>     const Axial<R> l = axial(f.o, f.z, q);
>     if (l.rho > R(0)) {
>       // Along the axis the feet are as far apart as the points. Around it a chord of length X
>       // leaves the tangent plane by X^2 / 2r.
>       const P<R> u = times(R(1) / l.rho, l.flat);
>       o.start(q, times(H * R(1.00001), f.z), times(X, cross(f.z, u)),
>               times(R(0.50001) * X * X / f.r, u));
>       return;
>     }
>   }
>   o.start(q, X);
> }
>
> // ---------------------------------------------------------------------------------------------
> // Writing a cell. All of it in float64.
>
> FG_HD double distance_error(double H, double D, double radii) {
>   return kUnit * (70.0 * H + 12.0 * (D + radii));
> }
>
> struct Sink {
>   float* to;  // null: only count
>   std::uint32_t size;
>
>   FG_HD void put(double v) {
>     if (to != nullptr) {
>       to[size] = static_cast<float>(v);
>     }
>     ++size;
>   }
>   FG_HD void put(const P<double>& v) {
>     put(v.x);
>     put(v.y);
>     put(v.z);
>   }
>   FG_HD void set(std::uint32_t at, std::uint32_t w) {
>     if (to != nullptr) {
>       std::memcpy(to + at, &w, 4);
>     }
>   }
>   FG_HD void put_word(std::uint32_t w) { set(size++, w); }
> };
>
> struct Writer {
>   PartsT<double> parts;
>   P<double> c;  // the centre of the cell
>   double H;     // from there to its corners
>   double D;     // nothing in the list is farther from a point of the cell
>   double eps;
>   Sink out;
>   std::uint32_t count;
>   std::uint32_t cost;
>   double error;
>
>   FG_HD void begin() {
>     out.size = 0;
>     count = cost = 0;
>     error = distance_error(H, D, 0.0);
>   }
>   FG_HD void worse(double e) { error = most(error, e); }
>
>   // a z R c: an axis as radial() reads it. X: how far from `from` points are asked about.
>   FG_HD std::uint32_t axis(const P<double>& o, const P<double>& z, double r, const P<double>& from,
>                            double X, bool with_z, double& radii) {
>     P<double> flat = from - o;
>     if (with_z) {
>       flat = flat - times(dot(flat, z), z);
>     }
>     const double rho = norm(flat);
>     out.put(flat);
>     if (with_z) {
>       out.put(z);
>     }
>     out.put(r);
>     out.put(rho - r);
>     if (rho < 4.0 * X) {
>       radii = most(radii, r);
>       return kDirect;
>     }
>     return 0U;
>   }
>
>   // One curve relative to `from`, for points within X of it. False: none of them has its nearest
>   // point there, and nothing is written.
>   FG_HD bool curve(const UseT<double>& u, const P<double>& n, const P<double>& from, double X,
>                    bool vote, double& radii) {
>     const CurveT<double>& k = parts.curves[u.curve];
>     const int part = span(k, from, X);
>     if (part == kNone || (k.kind == kPoint && beaten(parts, u, from, X))) {
>       return false;
>     }
>     const std::uint32_t at = out.size;
>     out.put_word(0);
>     if (!vote) {
>       out.put_word(u.name);
>       ++count;
>     }
>     std::uint32_t flags = k.flags;
>     if (k.kind == kLine) {
>       const double t = dot(from - k.o, k.z);
>       out.put(k.o + times(t, k.z) - from);
>       out.put(k.z);
>       out.put(-t);
>       out.put(k.len - t);
>       out.put(n);
>     } else if (k.kind == kCircle) {
>       if (part == kWhole) {
>         flags &= ~static_cast<std::uint32_t>(kArcMask);
>       }
>       flags |= axis(k.o, k.z, k.radius, from, X, true, radii);
>       out.put(dot(from - k.o, k.z));
>       out.put(n.x);
>       out.put(n.y);
>       if ((flags & kArcMask) != 0U) {
>         out.put(k.n0);
>         out.put(k.v0 - from);
>         out.put(k.n1);
>         out.put(k.v1 - from);
>       }
>     } else if (k.kind == kPoint) {
>       out.put(k.o - from);
>       out.put(n);
>     } else {
>       if (k.kind == kPatch) {
>         out.put_word(u.by);
>       }
>       out.put(k.lo - from);
>       out.put(k.hi - from);
>     }
>     out.set(at, k.kind | flags << 4);
>     return true;
>   }
>
>   FG_HD void entry(std::uint32_t use) {
>     const UseT<double>& u = parts.uses[use];
>     const CurveT<double>& k = parts.curves[u.curve];
>     double radii = 0.0;
>     if (curve(u, u.n, c, H, false, radii)) {
>       worse(distance_error(H, D, radii) + k.off);
>       cost += k.kind == kCircle ? 2 : 1;
>     }
>   }
>
>   // `votes`: the pieces of its boundary that can be nearest to a foot point of the cell. `limit`:
>   // none of them is farther from the foot of the centre. None: every foot is inside the face.
>   FG_HD bool face(std::uint32_t index, const std::uint32_t* votes, std::uint32_t voting,
>                   double limit) {
>     const FaceT<double>& f = parts.faces[index];
>     const std::uint32_t at = out.size;
>     out.put_word(0);
>     out.put_word(f.name);
>     out.put_word(0);
>     ++count;
>     double radii = 0.0;
>     std::uint32_t flags = 0;
>     if (f.kind == kPlane) {
>       out.put(times(f.sense, f.z));
>       out.put(f.sense * dot(c - f.o, f.z));
>     } else if (f.kind == kCone) {
>       const Axial<double> l = axial(f.o, f.z, c);
>       flags = axis(f.o, f.z, l.rho, c, H, true, radii);
>       out.put(f.sense);
>       out.put((l.rho - f.r) * f.c1 - l.up * f.s1);
>       out.put(l.rho * f.s1 + l.up * f.c1 + f.tip);
>       out.put(f.c1);
>       out.put(f.s1);
>     } else {
>       flags = axis(f.o, f.z, f.kind == kTorus ? f.big : f.r, c, H, f.kind != kSphere, radii);
>       out.put(f.sense);
>       if (f.kind == kTorus) {
>         out.put(dot(c - f.o, f.z));
>         out.put(f.r);
>         radii += f.r;
>       }
>     }
>     worse(distance_error(H, D, radii));
>     cost += f.kind == kPlane ? 1 : 2;
>     std::uint32_t written = 0;
>     if (voting != 0U) {
>       const std::uint32_t from = out.size;
>       const P<double> q = foot(f, c).q;
>       bool round = false;
>       const double X = spread(f, c, H, round) + eps;
>       const double wide = kUnit * (40.0 * H + 8.0 * norm(c - f.o));
>       out.put(0.0);
>       out.put(f.kind == kPlane ? 0.0 : 4.0 * wide);
>       out.put(q - c);
>       double vote_radii = 0.0;
>       double stray = 0.0;
>       for (std::uint32_t i = 0; i < voting; ++i) {
>         const UseT<double>& u = parts.uses[votes[i]];
>         if (curve(u, u.n, q, X, true, vote_radii)) {
>           ++written;
>           stray = most(stray, parts.curves[u.curve].off);
>         }
>       }
>       if (written > 1000U) {
>         return false;
>       }
>       const double foot_error = kUnit * (70.0 * H + 40.0 * (D + radii));
>       const double vote_error = kUnit * (70.0 * X + 30.0 * (limit + X + vote_radii));
>       const std::uint32_t end = out.size;
>       out.size = from;
>       out.put(2.0 * (foot_error + vote_error) + 6.0 * stray + 2.0 * kSame);
>       out.size = end;
>       out.set(at + 2, end - from);
>       worse(distance_error(H, D, radii) + stray);
>       cost += (written + 1) / 2;
>     }
>     out.set(at, f.kind | flags << 4 | written << 16);
>     return true;
>   }
> };
>
> }  // namespace fg::brep::brick
> ```
<!-- context:end -->

## Connections
- [[Anchors]] - `contains` [EXTRACTED]
- [[Axial]] - `contains` [EXTRACTED]
- [[Corners]] - `contains` [EXTRACTED]
- [[CurveT]] - `contains` [EXTRACTED]
- [[FaceT]] - `contains` [EXTRACTED]
- [[FootT]] - `contains` [EXTRACTED]
- [[NearT]] - `contains` [EXTRACTED]
- [[P]] - `contains` [EXTRACTED]
- [[PartsT]] - `contains` [EXTRACTED]
- [[Sink]] - `contains` [EXTRACTED]
- [[Span]] - `contains` [EXTRACTED]
- [[UseT]] - `contains` [EXTRACTED]
- [[across()]] - `contains` [EXTRACTED]
- [[away()]] - `contains` [EXTRACTED]
- [[axial()]] - `contains` [EXTRACTED]
- [[beaten()]] - `contains` [EXTRACTED]
- [[brick_fine.h]] - `imports` [EXTRACTED]
- [[brick_kernel.h]] - `imports` [EXTRACTED]
- [[brick_tree.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cross()_1]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[curve()]] - `contains` [EXTRACTED]
- [[distance_error()]] - `contains` [EXTRACTED]
- [[dot()]] - `contains` [EXTRACTED]
- [[entry()]] - `contains` [EXTRACTED]
- [[face()]] - `contains` [EXTRACTED]
- [[feet_of()]] - `contains` [EXTRACTED]
- [[foot()_1]] - `contains` [EXTRACTED]
- [[held()]] - `contains` [EXTRACTED]
- [[least()]] - `contains` [EXTRACTED]
- [[length()]] - `contains` [EXTRACTED]
- [[most()]] - `contains` [EXTRACTED]
- [[near_to()]] - `contains` [EXTRACTED]
- [[norm()]] - `contains` [EXTRACTED]
- [[operator+()]] - `contains` [EXTRACTED]
- [[root()]] - `contains` [EXTRACTED]
- [[span()]] - `contains` [EXTRACTED]
- [[spread()]] - `contains` [EXTRACTED]
- [[times()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11