---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 12"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_12
---

# trim.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/trim.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp) · 562 lines

Recent commits:

- 2026-12-09 · `234ede7d3` · Box faces by their trimmed edges, decide the cone apex once
- 2026-12-06 · `29ab9b77e` · face set: a hierarchy over the edges of a large face, and over the faces for rays
- 2026-12-06 · `1f6297236` · brep: count crossings with curve edges piece by piece
- 2026-12-06 · `9137e9217` · brep: faces with B-spline, hyperbola or parabola edges are evaluated
- 2026-12-05 · `72ee32b51` · brep: the face set, the field of an imported solid (P2 steps 3 to 8, 10)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Is a point of a face's surface inside the face? Answered on the surface: a path is followed
// from the point to a place whose side is known, and the crossings of the path with the face's
// boundary are counted. Every path lies in a plane (a straight line of the surface, or an arc of
// a circle), so a crossing is a place where an edge passes through that plane. That has a closed
// form for a line, a circle and an ellipse, and is a root of a polynomial for the pieces of a
// B-spline curve, a hyperbola or a parabola (bezier.h).
//
// Nothing is decided by a comparison that rounding could turn: every such comparison is made on
// intervals, and when one cannot be decided the answer is Maybe.
```

> [!abstract]- Full source (562 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Is a point of a face's surface inside the face? Answered on the surface: a path is followed
> // from the point to a place whose side is known, and the crossings of the path with the face's
> // boundary are counted. Every path lies in a plane (a straight line of the surface, or an arc of
> // a circle), so a crossing is a place where an edge passes through that plane. That has a closed
> // form for a line, a circle and an ellipse, and is a root of a polynomial for the pieces of a
> // B-spline curve, a hyperbola or a parabola (bezier.h).
> //
> // Nothing is decided by a comparison that rounding could turn: every such comparison is made on
> // intervals, and when one cannot be decided the answer is Maybe.
> #include <cmath>
> #include <vector>
>
> #include "face_set_data.h"
>
> namespace fg::brep {
> namespace {
>
> struct Path {
>   // Arc: on a sphere. Tube and Rim: arcs on a torus, about the tube and about the axis.
>   enum class Kind : std::uint8_t { Ray, Ruling, Arc, Tube, Rim };
>   Kind kind = Kind::Ray;
>   IVec3 a;           // a point of the plane the path lies in
>   IVec3 m;           // the normal of that plane
>   IVec3 q;           // where the path starts
>   IVec3 d;           // Ray, Ruling: the way it runs. The arcs: from the centre to the start
>   IVec3 o;           // Ruling: a point of the axis. The arcs: the centre
>   IVec3 u;           // Ruling: from the axis towards the path. The arcs: from the centre to the end
>   IVec3 s;           // Tube: from the torus's axis towards the path
>   double big = 0.0;  // Tube, Rim: the radius of the tube's centre circle
>   bool outer = true;  // Rim: the path is on the larger of the two circles its plane cuts
> };
>
> // Is a point of an arc's circle between the arc's two ends? The arc turns about the plane's
> // normal, by less than half a turn.
> Tri on_arc(const Path& p, const IVec3& v) {
>   return both(positive(dot(p.m, cross(p.d, v))), positive(dot(p.m, cross(v, p.u))));
> }
>
> // Is a point of the path's plane, and of the surface, on the path itself?
> Tri on_path(const Path& p, const IVec3& x) {
>   switch (p.kind) {
>     case Path::Kind::Ray:
>       return positive(dot(x - p.q, p.d));
>     case Path::Kind::Ruling:
>       // The plane cuts the surface along two straight lines. The path is on the nearer one.
>       return both(positive(dot(x - p.o, p.u)), positive(dot(x - p.q, p.d)));
>     case Path::Kind::Tube: {
>       // The plane cuts the torus in two circles, one on each side of the axis.
>       const IVec3 v = x - p.o;
>       return both(positive(dot(v, p.s) + Interval(p.big)), on_arc(p, v));
>     }
>     case Path::Kind::Rim: {
>       // The plane cuts the torus in two circles about the axis: one outside the tube's centre
>       // circle and one inside it.
>       const IVec3 v = x - p.o;
>       const Interval beyond = sqr_norm(v) - sqr(Interval(p.big));
>       return both(positive(p.outer ? beyond : -beyond), on_arc(p, v));
>     }
>     default:
>       return on_arc(p, x - p.o);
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
> // The two ends of an edge against the plane of a path.
> struct Ends {
>   int parity = 0;  // 1: the ends are on different sides, so the edge crosses an odd number of times
>   IVec3 p0;
>   IVec3 p1;
>   Interval g0;  // the heights of the two ends above the plane
>   Interval g1;
> };
>
> // Reads the two ends of a stretch that is not closed. An end too close to the plane to tell its
> // side is written to `unsure`. Returns how many were written.
> int read_ends(const IVec3& p0, const IVec3& p1, const Path& path, Ends& ends, IVec3* unsure) {
>   ends.p0 = p0;
>   ends.p1 = p1;
>   ends.g0 = dot(ends.p0 - path.a, path.m);
>   ends.g1 = dot(ends.p1 - path.a, path.m);
>   bool unsure0 = false;
>   bool unsure1 = false;
>   const bool up0 = above(ends.g0, unsure0);
>   const bool up1 = above(ends.g1, unsure1);
>   ends.parity = up0 != up1 ? 1 : 0;
>   int written = 0;
>   if (unsure0) {
>     unsure[written++] = ends.p0;
>   }
>   if (unsure1) {
>     unsure[written++] = ends.p1;
>   }
>   return written;
> }
>
> int read_ends(const FaceSet::Data& d, const PEdge& e, const Path& path, Ends& ends, IVec3* unsure) {
>   return read_ends(IVec3(d.vertices[e.v0].point), IVec3(d.vertices[e.v1].point), path, ends,
>                    unsure);
> }
>
> // What the ends of an edge still ask for after its `certain` crossings: it lies at the places
> // that could not be told apart from an end or from a place where the curve only touches the
> // plane, and counts only when all of those are on the same side of the path's own ends. `unsure`
> // has room for two more places. False: cannot tell.
> bool settle(const FaceSet::Data& d, const Path& path, const Ends& ends, bool closed, int certain,
>             IVec3* unsure, int unsure_count, int& count) {
>   const int extra = (ends.parity + certain) & 1;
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
>     if (abs(ends.g0).lo() <= near) {
>       unsure[unsure_count++] = ends.p0;
>     }
>     if (abs(ends.g1).lo() <= near) {
>       unsure[unsure_count++] = ends.p1;
>     }
>     if (unsure_count == 0) {
>       unsure[unsure_count++] = ends.p0;
>       unsure[unsure_count++] = ends.p1;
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
> // The crossings of an edge on a B-spline curve, a hyperbola or a parabola.
> //
> // Each piece is counted as an edge of its own, from joint to joint. A joint is put on one side
> // of the plane, the same for the two pieces that meet there, as a vertex is for the two edges
> // that meet at it. So a crossing at a joint, which both pieces report, is counted once, and
> // whatever a piece's ends still ask for is looked for next to that piece only. (Counting the
> // whole edge at once left a crossing at a joint, reported once as certain and once as not,
> // beside a far one that was not certain either, and then nothing could be decided: A9.)
> bool cross_pieces(const FaceSet::Data& d, const PEdge& e, const Path& path, int& count) {
>   const PieceCurve& curve = d.curves[e.pieces];
>   const IVec3 first(d.vertices[e.v0].point);
>   const IVec3 last(d.vertices[e.v1].point);
>   thread_local std::vector<Crossing> found;
>   thread_local std::vector<IVec3> unsure;
>   // A curve whose box is clear of the plane does not meet it. Only its ends, which may stand
>   // off the curve by the file's tolerance, can still ask for a crossing.
>   const Interval side = dot(IVec3(curve.box) - path.a, path.m);
>   if (side.lo() > 0.0 || side.hi() < 0.0) {
>     Ends ends;
>     IVec3 room[4];
>     const int written = read_ends(first, last, path, ends, room);
>     return settle(d, path, ends, false, 0, room, written, count);
>   }
>   crossings(curve, path.a, path.m, found);
>   const auto pieces = static_cast<std::uint32_t>(curve.pieces.size());
>   std::size_t next = 0;
>   IVec3 start = first;
>   for (std::uint32_t k = 0; k < pieces; ++k) {
>     const IVec3 end = k + 1 < pieces ? point_at(curve, k + 1, Interval(0.0)) : last;
>     Ends ends;
>     unsure.resize(2);
>     unsure.resize(static_cast<std::size_t>(read_ends(start, end, path, ends, unsure.data())));
>     int certain = 0;
>     for (; next < found.size() && found[next].piece == k; ++next) {
>       const Crossing& place = found[next];
>       if (!place.certain) {
>         unsure.push_back(place.at);
>         continue;
>       }
>       ++certain;
>       const Tri t = on_path(path, place.at);
>       if (t == Tri::Maybe) {
>         return false;
>       }
>       count += t == Tri::Yes ? 1 : 0;
>     }
>     const std::size_t unsure_count = unsure.size();
>     unsure.resize(unsure_count + 2);
>     if (!settle(d, path, ends, false, certain, unsure.data(), static_cast<int>(unsure_count),
>                 count)) {
>       return false;
>     }
>     start = end;
>   }
>   return true;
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
>   if (e.pieces != kNoIndex) {
>     return cross_pieces(d, e, path, count);
>   }
>   const Stretch& st = e.st;
>   const bool line = st.kind == CurveKind::Line;
>   const bool closed = !line && st.sweep == Sweep::Full;
>   IVec3 unsure[6];
>   int unsure_count = 0;
>   Ends ends;
>   if (!closed) {
>     unsure_count = read_ends(d, e, path, ends, unsure);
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
>   return settle(d, path, ends, closed, certain, unsure, unsure_count, count);
> }
>
> // Does the path cross the face's boundary an odd number of times?
> //
> // On a face with many edges, whole groups of them are left out by the box around the group: when
> // the box is clear of the path's plane, or no point of it can be on the path. An edge in such a
> // box adds nothing to the count. Its ends are in the box too, so they are certainly on the side
> // the box is on, also for the neighbouring edges that are looked at.
> Tri odd(const FaceSet::Data& d, const PFace& f, const Path& path) {
>   int count = 0;
>   const auto clear = [&](const Box3& b) {
>     if (f.nodes.empty()) {
>       return false;  // with few edges the edges themselves are as quick to ask
>     }
>     const IVec3 box(b);
>     const Interval side = dot(box - path.a, path.m);
>     return side.lo() > 0.0 || side.hi() < 0.0 || on_path(path, box) == Tri::No;
>   };
>   const bool told = for_edges(d.edges, f, clear, [&](std::uint32_t i) {
>     return cross_edge(d, d.edges[f.trim[i].edge], path, count);
>   });
>   return !told ? Tri::Maybe : ((count & 1) != 0 ? Tri::Yes : Tri::No);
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
>   // Near the apex the side is known from when the face was prepared, if the boundary keeps clear.
>   if (cone && f.apex != Tri::Maybe) {
>     const Interval up = l.z + Interval(f.g.r) / Interval(f.g.k);
>     if (sqrt(sqr(l.x) + sqr(l.y) + sqr(up)).hi() < f.apex_clear) {
>       return f.apex;
>     }
>   }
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
> // A face that is a rectangle in the torus's two angles needs no path. Any other face is asked
> // along the two ways of face_set_data.h, to a point whose side was found when the solid was
> // prepared: the side changes with every crossing on the way.
> Tri in_torus(const FaceSet::Data& d, const PFace& f, const IVec3& q) {
>   if (f.known.empty()) {
>     const IVec3 l = to_frame(f.g.frame, q);
>     const Interval rho = sqrt(sqr(l.x) + sqr(l.y));
>     return both(on_stretch(f.around, l.x, l.y), on_stretch(f.tube, rho - Interval(f.g.big), l.z));
>   }
>   Tri to_ring[kRings] = {Tri::Maybe, Tri::Maybe, Tri::Maybe};
>   bool asked[kRings] = {false, false, false};
>   for (const KnownPoint& known : f.known) {
>     const int ring = known.ring;
>     if (!asked[ring]) {
>       to_ring[ring] = torus_to_ring(d, f, q, ring);
>       asked[ring] = true;
>     }
>     if (to_ring[ring] == Tri::Maybe) {
>       continue;
>     }
>     const Tri along = torus_along_ring(d, f, q, IVec3(known.point), ring);
>     if (along != Tri::Maybe) {
>       // The same answer on both ways: an even number of crossings in all.
>       return ((to_ring[ring] == along) == known.inside) ? Tri::Yes : Tri::No;
>     }
>   }
>   return Tri::Maybe;
> }
>
> }  // namespace
>
> // The rings are at 0.7, 2.3 and 4.1 radians of the turn about the tube: places where no part is
> // likely to have an edge along the ring.
> Vec3 ring_point(const SurfaceGeom& g, const Vec3& p, int ring, int sixths) {
>   const Vec3 l = to_local(g.frame, p);
>   const double rho = std::sqrt(l.x * l.x + l.y * l.y);
>   if (!(rho > 0.0)) {
>     return p;
>   }
>   double c = l.x / rho;
>   double s = l.y / rho;
>   const double half = sixths > 0 ? 0.8660254037844386 : -0.8660254037844386;
>   for (int i = sixths > 0 ? sixths : -sixths; i > 0; --i) {
>     const double turned = 0.5 * c - half * s;
>     s = half * c + 0.5 * s;
>     c = turned;
>   }
>   const double reach = g.big + g.r * kTurn[ring][0];
>   return to_world(g.frame, Vec3{reach * c, reach * s, g.r * kTurn[ring][1]});
> }
>
> Tri torus_to_ring(const FaceSet::Data& d, const PFace& f, const IVec3& q, int ring) {
>   const Frame3& frame = f.g.frame;
>   const IVec3 z(frame.z);
>   const IVec3 l = to_frame(frame, q);
>   Path path;
>   path.kind = Path::Kind::Tube;
>   path.big = f.g.big;
>   if (!direction(l.x * IVec3(frame.x) + l.y * IVec3(frame.y), path.s)) {
>     return Tri::Maybe;
>   }
>   path.o = IVec3(frame.origin) + Interval(f.g.big) * path.s;  // the centre of the tube here
>   path.a = path.o;
>   path.m = cross(path.s, z);  // the turn about the tube grows about this
>   const IVec3 from = q - path.o;
>   const IVec3 to = Interval(kTurn[ring][0]) * path.s + Interval(kTurn[ring][1]) * z;
>   const Interval turn = dot(path.m, cross(from, to));
>   if (turn.lo() > 0.0) {
>     path.d = from;
>     path.u = to;
>   } else if (turn.hi() < 0.0) {
>     path.d = to;
>     path.u = from;
>   } else {
>     return Tri::Maybe;  // on the ring itself, or opposite it: another ring will do
>   }
>   return odd(d, f, path);
> }
>
> Tri torus_along_ring(const FaceSet::Data& d, const PFace& f, const IVec3& a, const IVec3& b,
>                      int ring) {
>   const Frame3& frame = f.g.frame;
>   const IVec3 x(frame.x);
>   const IVec3 y(frame.y);
>   const IVec3 z(frame.z);
>   const IVec3 la = to_frame(frame, a);
>   const IVec3 lb = to_frame(frame, b);
>   Path path;
>   path.kind = Path::Kind::Rim;
>   path.big = f.g.big;
>   path.outer = kTurn[ring][0] > 0.0;
>   if (!direction(la.x * x + la.y * y, path.d) || !direction(lb.x * x + lb.y * y, path.u)) {
>     return Tri::Maybe;
>   }
>   path.o = IVec3(frame.origin) + (Interval(f.g.r) * Interval(kTurn[ring][1])) * z;
>   path.a = path.o;
>   // Neither close together nor opposite each other: there the shorter way has no certain side.
>   const IVec3 n = cross(path.d, path.u);
>   if (!(sqr_norm(n).lo() >= 0.02)) {
>     return Tri::Maybe;
>   }
>   const Interval turn = dot(z, n);
>   if (turn.lo() > 0.0) {
>     path.m = z;
>   } else if (turn.hi() < 0.0) {
>     path.m = Interval(-1.0) * z;
>   } else {
>     return Tri::Maybe;
>   }
>   return odd(d, f, path);
> }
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
>       return in_torus(d, f, q);
>   }
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[E4 a crossing of a path with such an edge counts only when it is certain (one simple root strictly inside a piece); the rest is settled by the ends of the stretch or the path answers cannot tell]] - `rationale_for` [INFERRED]
- [[E6 a torus face that is no rectangle in its two angles is tested with three rings; the rectangle reading is tried first]] - `rationale_for` [INFERRED]
- [[Ends_1]] - `contains` [EXTRACTED]
- [[Path]] - `contains` [EXTRACTED]
- [[above()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cross_edge()]] - `contains` [EXTRACTED]
- [[cross_pieces()]] - `contains` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[in_plane()]] - `contains` [EXTRACTED]
- [[in_ruled()]] - `contains` [EXTRACTED]
- [[in_sphere()]] - `contains` [EXTRACTED]
- [[in_torus()]] - `contains` [EXTRACTED]
- [[in_trim()]] - `contains` [EXTRACTED]
- [[odd()]] - `contains` [EXTRACTED]
- [[on_arc()]] - `contains` [EXTRACTED]
- [[on_path()]] - `contains` [EXTRACTED]
- [[read_ends()]] - `contains` [EXTRACTED]
- [[ring_point()]] - `contains` [EXTRACTED]
- [[settle()]] - `contains` [EXTRACTED]
- [[torus_along_ring()]] - `contains` [EXTRACTED]
- [[torus_to_ring()]] - `contains` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_12