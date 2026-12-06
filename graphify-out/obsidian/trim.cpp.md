---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# trim.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/trim.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp) · 330 lines

Recent commits:

- 2026-12-05 · `72ee32b` · brep: the face set, the field of an imported solid (P2 steps 3 to 8, 10)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Is a point of a face's surface inside the face? Answered on the surface: a path is followed
// from the point to a place whose side is known, and the crossings of the path with the face's
// boundary are counted. Every path lies in a plane (a straight line of the surface, or an arc of
// a great circle), so a crossing is a place where an edge passes through that plane, which has a
// closed form for a line, a circle and an ellipse.
//
// Nothing is decided by a comparison that rounding could turn: every such comparison is made on
// intervals, and when one cannot be decided the answer is Maybe.
```

> [!abstract]- Full source (330 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Is a point of a face's surface inside the face? Answered on the surface: a path is followed
> // from the point to a place whose side is known, and the crossings of the path with the face's
> // boundary are counted. Every path lies in a plane (a straight line of the surface, or an arc of
> // a great circle), so a crossing is a place where an edge passes through that plane, which has a
> // closed form for a line, a circle and an ellipse.
> //
> // Nothing is decided by a comparison that rounding could turn: every such comparison is made on
> // intervals, and when one cannot be decided the answer is Maybe.
> #include "face_set_data.h"
>
> namespace fg::brep {
> namespace {
>
> struct Path {
>   enum class Kind : std::uint8_t { Ray, Ruling, Arc };
>   Kind kind = Kind::Ray;
>   IVec3 a;  // a point of the plane the path lies in
>   IVec3 m;  // the normal of that plane
>   IVec3 q;  // where the path starts
>   IVec3 d;  // Ray, Ruling: the way it runs. Arc: from the centre to its start
>   IVec3 o;  // Ruling: a point of the axis. Arc: the centre
>   IVec3 u;  // Ruling: from the axis towards the path. Arc: from the centre to its end
> };
>
> // Is a point of the path's plane, and of the surface, on the path itself?
> Tri on_path(const Path& p, const IVec3& x) {
>   switch (p.kind) {
>     case Path::Kind::Ray:
>       return positive(dot(x - p.q, p.d));
>     case Path::Kind::Ruling:
>       // The plane cuts the surface along two straight lines. The path is on the nearer one.
>       return both(positive(dot(x - p.o, p.u)), positive(dot(x - p.q, p.d)));
>     default: {
>       const IVec3 v = x - p.o;
>       return both(positive(dot(p.m, cross(p.d, v))), positive(dot(p.m, cross(v, p.u))));
>     }
>   }
> }
>
> // The side of the plane a vertex is on. A vertex too close to tell is put on the positive side,
> // and since the same vertex point is used for every edge that ends there, all of them see it on
> // that side. That is what keeps the count of crossings consistent around a loop.
> bool above(const Interval& g, bool& unsure) {
>   if (g.lo() > 0.0) {
>     return true;
>   }
>   if (!(g.hi() < 0.0)) {
>     unsure = true;
>     return true;
>   }
>   return false;
> }
>
> // Adds to `count` the crossings of one edge with the path. False: cannot tell.
> //
> // The two ends of the edge say whether the number of crossings is odd or even. The places where
> // the curve passes through the plane say where the crossings are. A place that is certainly on
> // the edge is one crossing. Whatever the ends then still ask for lies at the places that could
> // not be told apart from an end, and counts only when all of those are on the same side of the
> // path's own ends.
> bool cross_edge(const FaceSet::Data& d, const PEdge& e, const Path& path, int& count) {
>   const Stretch& st = e.st;
>   const bool line = st.kind == CurveKind::Line;
>   const bool closed = !line && st.sweep == Sweep::Full;
>   IVec3 unsure[6];
>   int unsure_count = 0;
>   int parity = 0;
>   IVec3 p0;
>   IVec3 p1;
>   Interval g0;
>   Interval g1;
>   if (!closed) {
>     p0 = IVec3(d.vertices[e.v0].point);
>     p1 = IVec3(d.vertices[e.v1].point);
>     g0 = dot(p0 - path.a, path.m);
>     g1 = dot(p1 - path.a, path.m);
>     bool unsure0 = false;
>     bool unsure1 = false;
>     const bool up0 = above(g0, unsure0);
>     const bool up1 = above(g1, unsure1);
>     parity = up0 != up1 ? 1 : 0;
>     if (unsure0) {
>       unsure[unsure_count++] = p0;
>     }
>     if (unsure1) {
>       unsure[unsure_count++] = p1;
>     }
>   }
>   struct Spot {
>     IVec3 at;
>     Tri on = Tri::Maybe;
>   };
>   Spot spot[2];
>   int spots = 0;
>   const IVec3 from_plane = IVec3(st.frame.origin) - path.a;
>   if (line) {
>     const Interval at0 = dot(from_plane, path.m);
>     const Interval slope = dot(IVec3(st.frame.x), path.m);
>     if (slope.lo() > 0.0 || slope.hi() < 0.0) {
>       const Interval t = -at0 / slope;
>       if (!(t.hi() < st.t0 || t.lo() > st.t1)) {
>         const bool inside = t.lo() > st.t0 && t.hi() < st.t1;
>         spot[spots++] = {point_at(st, clamp(t, st.t0, st.t1)), inside ? Tri::Yes : Tri::Maybe};
>       }
>     } else {
>       // The edge runs along the plane, as far as the numbers can tell.
>       const Interval all = at0 + Interval(st.t0, st.t1) * slope;
>       if (!(all.lo() > 0.0 || all.hi() < 0.0)) {
>         spot[spots++] = {hull(start_of(st), end_of(st)), Tri::Maybe};
>       }
>     }
>   } else {
>     // Along the curve the height above the plane is C + A cos t + B sin t.
>     const Interval C = dot(from_plane, path.m);
>     const Interval A = Interval(st.a) * dot(IVec3(st.frame.x), path.m);
>     const Interval B = Interval(st.b) * dot(IVec3(st.frame.y), path.m);
>     const Interval swing = sqrt(sqr(A) + sqr(B));
>     if (!(swing.lo() > 0.0)) {
>       // The curve lies in a plane parallel to this one: beside it, or in it.
>       if (!(C.lo() > 0.0 || C.hi() < 0.0)) {
>         return false;
>       }
>     } else {
>       const Interval k = C / swing;
>       const Interval rest = Interval(1.0) - sqr(k);
>       if (!(rest.hi() < 0.0)) {
>         // Where the curve only touches the plane the two places run together and may not exist.
>         const bool touching = !(rest.lo() > 0.0);
>         const Interval s = sqrt(max(rest, Interval(0.0)));
>         const Interval nc = A / swing;
>         const Interval ns = B / swing;
>         for (const double side : {1.0, -1.0}) {
>           const Interval c = -(k * nc) - Interval(side) * s * ns;
>           const Interval sn = -(k * ns) + Interval(side) * s * nc;
>           Tri on = on_stretch(st, c, sn);
>           if (on == Tri::No) {
>             continue;
>           }
>           if (touching) {
>             on = Tri::Maybe;
>           }
>           spot[spots++] = {point_at(st, c, sn), on};
>         }
>       }
>     }
>   }
>   int certain = 0;
>   for (int i = 0; i < spots; ++i) {
>     if (spot[i].on != Tri::Yes) {
>       unsure[unsure_count++] = spot[i].at;
>       continue;
>     }
>     ++certain;
>     const Tri t = on_path(path, spot[i].at);
>     if (t == Tri::Maybe) {
>       return false;
>     }
>     count += t == Tri::Yes ? 1 : 0;
>   }
>   const int extra = (parity + certain) & 1;
>   if (unsure_count == 0) {
>     if (extra == 0) {
>       return true;
>     }
>     if (closed) {
>       return false;
>     }
>     // The ends ask for a crossing that the curve does not have: at one end the curve stops on
>     // the other side of the plane than its vertex, which a file's tolerance allows. The crossing
>     // is at that end.
>     const double near = 4.0 * d.info.tolerance + d.slack;
>     if (abs(g0).lo() <= near) {
>       unsure[unsure_count++] = p0;
>     }
>     if (abs(g1).lo() <= near) {
>       unsure[unsure_count++] = p1;
>     }
>     if (unsure_count == 0) {
>       unsure[unsure_count++] = p0;
>       unsure[unsure_count++] = p1;
>     }
>   }
>   const Tri first = on_path(path, unsure[0]);
>   if (first == Tri::Maybe) {
>     return false;
>   }
>   for (int i = 1; i < unsure_count; ++i) {
>     if (on_path(path, unsure[i]) != first) {
>       return false;
>     }
>   }
>   count += first == Tri::Yes ? extra : 0;
>   return true;
> }
>
> // Does the path cross the face's boundary an odd number of times?
> Tri odd(const FaceSet::Data& d, const PFace& f, const Path& path) {
>   int count = 0;
>   for (const TrimUse& use : f.trim) {
>     if (!cross_edge(d, d.edges[use.edge], path, count)) {
>       return Tri::Maybe;
>     }
>   }
>   return (count & 1) != 0 ? Tri::Yes : Tri::No;
> }
>
> // Three directions that no part is likely to have an edge along: 0.7, 2.3 and 4.1 radians.
> constexpr double kTurn[3][2] = {{0.7648421872844885, 0.644217687237691},
>                                 {-0.6662760212798241, 0.7457052121767203},
>                                 {-0.5748239465332692, -0.8182771110644103}};
>
> // A straight ray in the plane. The face is bounded, so far out the ray is outside it.
> Tri in_plane(const FaceSet::Data& d, const PFace& f, const IVec3& q) {
>   const IVec3 x(f.g.frame.x);
>   const IVec3 y(f.g.frame.y);
>   Path path;
>   path.kind = Path::Kind::Ray;
>   path.q = q;
>   path.a = q;
>   for (const auto& t : kTurn) {
>     path.d = Interval(t[0]) * x + Interval(t[1]) * y;
>     path.m = Interval(t[0]) * y - Interval(t[1]) * x;
>     const Tri r = odd(d, f, path);
>     if (r != Tri::Maybe) {
>       return r;
>     }
>   }
>   return Tri::Maybe;
> }
>
> // The straight line of a cylinder or a cone through the point. The face is bounded and the line
> // is not, so far along it the line is outside the face. On a cone it runs away from the apex.
> Tri in_ruled(const FaceSet::Data& d, const PFace& f, const IVec3& q) {
>   const Frame3& frame = f.g.frame;
>   const bool cone = f.g.kind == SurfaceKind::Cone;
>   const IVec3 l = to_frame(frame, q);
>   const IVec3 z(frame.z);
>   Path path;
>   path.kind = Path::Kind::Ruling;
>   path.q = q;
>   path.o = IVec3(frame.origin);
>   path.a = path.o;
>   if (direction(l.x * IVec3(frame.x) + l.y * IVec3(frame.y), path.u)) {
>     path.m = cross(z, path.u);
>     for (const double way : {1.0, -1.0}) {
>       path.d = Interval(way) * z;
>       const Tri r = odd(d, f, path);
>       if (r != Tri::Maybe || cone) {
>         return r;
>       }
>     }
>     return Tri::Maybe;
>   }
>   if (!cone) {
>     return Tri::Maybe;
>   }
>   // The apex: every straight line of the cone starts here, and any of them will do.
>   for (const auto& t : kTurn) {
>     path.u = Interval(t[0]) * IVec3(frame.x) + Interval(t[1]) * IVec3(frame.y);
>     path.m = cross(z, path.u);
>     path.d = z;
>     const Tri r = odd(d, f, path);
>     if (r != Tri::Maybe) {
>       return r;
>     }
>   }
>   return Tri::Maybe;
> }
>
> // An arc of a great circle from the point to a place whose side is known. A sphere has no far
> // end to count from, so the known places are found when the solid is prepared.
> Tri in_sphere(const FaceSet::Data& d, const PFace& f, const IVec3& q) {
>   Path path;
>   path.kind = Path::Kind::Arc;
>   path.q = q;
>   path.o = IVec3(f.g.frame.origin);
>   path.a = path.o;
>   path.d = q - path.o;
>   const double r2 = f.g.r * f.g.r;
>   for (const KnownPoint& known : f.known) {
>     path.u = IVec3(known.point) - path.o;
>     const IVec3 n = cross(path.d, path.u);
>     // Neither next to the known place nor opposite it: there the arc has no plane to lie in.
>     if (!(sqr_norm(n).lo() >= 0.02 * r2 * r2) || !direction(n, path.m)) {
>       continue;
>     }
>     const Tri r = odd(d, f, path);
>     if (r != Tri::Maybe) {
>       return ((r == Tri::Yes) != known.inside) ? Tri::Yes : Tri::No;
>     }
>   }
>   return Tri::Maybe;
> }
>
> // The face is a rectangle in the torus's two angles, so no path is needed.
> Tri in_torus(const PFace& f, const IVec3& q) {
>   const IVec3 l = to_frame(f.g.frame, q);
>   const Interval rho = sqrt(sqr(l.x) + sqr(l.y));
>   return both(on_stretch(f.around, l.x, l.y), on_stretch(f.tube, rho - Interval(f.g.big), l.z));
> }
>
> }  // namespace
>
> Tri in_trim(const FaceSet::Data& d, const PFace& f, const IVec3& q) {
>   if (!f.exact) {
>     return Tri::Maybe;
>   }
>   if (f.trim.empty()) {
>     return Tri::Yes;  // a whole sphere or a whole torus
>   }
>   if (q.x.lo() > f.box.hi.x || q.x.hi() < f.box.lo.x || q.y.lo() > f.box.hi.y ||
>       q.y.hi() < f.box.lo.y || q.z.lo() > f.box.hi.z || q.z.hi() < f.box.lo.z) {
>     return Tri::No;
>   }
>   switch (f.g.kind) {
>     case SurfaceKind::Plane:
>       return in_plane(d, f, q);
>     case SurfaceKind::Cylinder:
>     case SurfaceKind::Cone:
>       return in_ruled(d, f, q);
>     case SurfaceKind::Sphere:
>       return in_sphere(d, f, q);
>     default:
>       return in_torus(f, q);
>   }
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[Path]] - `contains` [EXTRACTED]
- [[above()]] - `contains` [EXTRACTED]
- [[cross_edge()]] - `contains` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[in_plane()]] - `contains` [EXTRACTED]
- [[in_ruled()]] - `contains` [EXTRACTED]
- [[in_sphere()]] - `contains` [EXTRACTED]
- [[in_torus()]] - `contains` [EXTRACTED]
- [[in_trim()]] - `contains` [EXTRACTED]
- [[odd()]] - `contains` [EXTRACTED]
- [[on_path()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders