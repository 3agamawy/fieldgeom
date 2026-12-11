---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# face_set_build.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/face_set_build.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp) · 1,660 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-09 · `22baa4db7` · face set: search every solid for a surface through itself, the old way kept
- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-09 · `234ede7d3` · Box faces by their trimmed edges, decide the cone apex once
- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-08 · `71b6088db` · A solid whose surface passes through itself is read as one body
- 2026-12-08 · `835fad907` · Reader: solids that touch themselves, corners written twice and loops written the wrong way round
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-06 · `29ab9b77e` · face set: a hierarchy over the edges of a large face, and over the faces for rays
- 2026-12-06 · `961259f50` · brep: a small torus face with such edges finds its starting points
- and 5 earlier

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Preparing a solid: everything a query needs that does not depend on the query point.
```

> [!abstract]- Full source (1,660 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Preparing a solid: everything a query needs that does not depend on the query point.
> #include <algorithm>
> #include <atomic>
> #include <bit>
> #include <cmath>
> #include <cstdio>
> #include <functional>
> #include <limits>
> #include <map>
> #include <string>
> #include <string_view>
> #include <thread>
>
> #include "face_set_data.h"
> #include "fieldgeom/brep/tessellate.h"
>
> namespace fg::brep {
> namespace {
>
> constexpr double kPi = 3.141592653589793;
>
> std::string ref(const SourceRef& s) { return "#" + std::to_string(s.entity_id); }
>
> // The stretch of its curve that an edge covers, from the vertex where the parameter is lowest.
> // False when the edge has no exact curve or its numbers describe no stretch.
> bool make_stretch(const Model& m, const Edge& e, Stretch& st) {
>   if (e.curve >= m.curves.size() || e.v0 >= m.vertices.size() || e.v1 >= m.vertices.size()) {
>     return false;
>   }
>   const Curve& c = m.curves[e.curve];
>   if (!is_exact(c.kind)) {
>     return false;
>   }
>   st.kind = c.kind;
>   st.frame = c.frame;
>   const Vec3 from = to_local(c.frame, m.vertices[e.same_sense ? e.v0 : e.v1].point);
>   const Vec3 to = to_local(c.frame, m.vertices[e.same_sense ? e.v1 : e.v0].point);
>   if (c.kind == CurveKind::Line) {
>     st.t0 = from.x;
>     st.t1 = to.x;
>     return std::isfinite(st.t0) && std::isfinite(st.t1) && st.t0 < st.t1;
>   }
>   st.a = c.params[0];
>   st.b = c.kind == CurveKind::Circle ? c.params[0] : c.params[1];
>   if (!(st.a > 0.0 && st.b > 0.0 && std::isfinite(st.a) && std::isfinite(st.b))) {
>     return false;
>   }
>   st.d0 = {from.x / st.a, from.y / st.b};
>   st.d1 = {to.x / st.a, to.y / st.b};
>   const auto usable = [](const Dir2& d) {
>     const double len = std::hypot(d.c, d.s);
>     return std::isfinite(len) && len > 1e-6;
>   };
>   if (!usable(st.d0) || !usable(st.d1)) {
>     return false;
>   }
>   if (e.v0 == e.v1) {
>     st.sweep = Sweep::Full;
>     st.d1 = st.d0;
>     return true;
>   }
>   // Less or more than half a turn: the sign of the cross product, taken on intervals because
>   // on_stretch reads the two directions as exact numbers.
>   const Interval turn =
>       Interval(st.d0.c) * Interval(st.d1.s) - Interval(st.d0.s) * Interval(st.d1.c);
>   if (turn.lo() > 0.0) {
>     st.sweep = Sweep::Minor;
>   } else if (turn.hi() < 0.0) {
>     st.sweep = Sweep::Major;
>   } else if (st.d0.c * st.d1.c + st.d0.s * st.d1.s < 0.0) {
>     st.sweep = Sweep::Half;
>   } else if (std::fabs(e.t1 - e.t0) > kPi) {
>     st.sweep = Sweep::Full;
>     st.d1 = st.d0;
>   } else {
>     return false;  // two vertices in one place
>   }
>   return true;
> }
>
> // The part of a turn from one direction to another, the way the angle grows.
> bool arc_between(const Dir2& from, const Dir2& to, Stretch& out) {
>   out.kind = CurveKind::Circle;
>   out.d0 = from;
>   out.d1 = to;
>   const Interval turn = Interval(from.c) * Interval(to.s) - Interval(from.s) * Interval(to.c);
>   if (turn.lo() > 0.0) {
>     out.sweep = Sweep::Minor;
>   } else if (turn.hi() < 0.0) {
>     out.sweep = Sweep::Major;
>   } else if (from.c * to.c + from.s * to.s < 0.0) {
>     out.sweep = Sweep::Half;
>   } else {
>     return false;
>   }
>   return true;
> }
>
> Box3 grown(const Box3& b, double by) { return inflate(IVec3(b), by).box(); }
>
> // A box around one edge, whatever its curve. `pieces`: the edge's stretch of a B-spline curve,
> // a hyperbola or a parabola, when it has one. False when nothing bounds the edge.
> bool edge_box(const Model& m, const Edge& e, const PieceCurve* pieces, Box3& out) {
>   if (e.curve >= m.curves.size() || e.v0 >= m.vertices.size() || e.v1 >= m.vertices.size()) {
>     return false;
>   }
>   if (pieces != nullptr) {
>     out = pieces->box;
>     return out.is_finite();
>   }
>   const Curve& c = m.curves[e.curve];
>   const Vec3 a = m.vertices[e.v0].point;
>   const Vec3 b = m.vertices[e.v1].point;
>   switch (c.kind) {
>     case CurveKind::Line:
>       out = hull(IVec3(a), IVec3(b)).box();
>       return is_finite(a) && is_finite(b);
>     case CurveKind::Circle:
>     case CurveKind::Ellipse: {
>       Stretch whole;
>       whole.kind = c.kind;
>       whole.frame = c.frame;
>       whole.a = c.params[0];
>       whole.b = c.kind == CurveKind::Circle ? c.params[0] : c.params[1];
>       if (!(whole.a > 0.0 && whole.b > 0.0 && std::isfinite(whole.a) && std::isfinite(whole.b))) {
>         return false;
>       }
>       out = box_of(whole);
>       return out.is_finite();
>     }
>     case CurveKind::BSpline: {
>       // A B-spline curve that is not evaluated still stays inside the hull of its control
>       // points, as long as its numbers describe a curve at all.
>       if (c.spline >= m.splines.size() || !inside_its_points(m.splines[c.spline])) {
>         return false;
>       }
>       bool first = true;
>       for (const Vec3& p : m.splines[c.spline].points) {
>         out = first ? Box3{p, p} : hull(out, Box3{p, p});
>         first = false;
>       }
>       return true;
>     }
>     default:
>       return false;
>   }
> }
>
> // Builds the hierarchy over order[first .. first+count), halving at the longest side of each box.
> // `box` gives the box of an item. Returns the position of the node made.
> template <class BoxOf>
> std::uint32_t grow(std::vector<Node>& nodes, std::vector<std::uint32_t>& order, std::uint32_t first,
>                    std::uint32_t count, const BoxOf& box) {
>   Node node;
>   node.box = box(order[first]);
>   for (std::uint32_t i = 1; i < count; ++i) {
>     node.box = hull(node.box, box(order[first + i]));
>   }
>   const auto index = static_cast<std::uint32_t>(nodes.size());
>   nodes.push_back(node);
>   if (count <= 2) {
>     nodes[index].first = first;
>     nodes[index].count = count;
>     return index;
>   }
>   const Vec3 size = node.box.hi - node.box.lo;
>   const int axis = size.x >= size.y && size.x >= size.z ? 0 : (size.y >= size.z ? 1 : 2);
>   const auto middle = [&](std::uint32_t item) {
>     const Box3& b = box(item);
>     return axis == 0 ? b.lo.x + b.hi.x : (axis == 1 ? b.lo.y + b.hi.y : b.lo.z + b.hi.z);
>   };
>   std::sort(order.begin() + first, order.begin() + first + count,
>             [&](std::uint32_t a, std::uint32_t b) {
>               const double ma = middle(a);
>               const double mb = middle(b);
>               return ma != mb ? ma < mb : a < b;
>             });
>   const std::uint32_t half = count / 2;
>   const std::uint32_t left = grow(nodes, order, first, half, box);
>   const std::uint32_t right = grow(nodes, order, first + half, count - half, box);
>   nodes[index].child[0] = left;
>   nodes[index].child[1] = right;
>   return index;
> }
>
> // A box that certainly contains the face. `geom`: the surface is one of the five kinds.
> // `edge_of`: the prepared edge of every model edge that a face of the solid uses, and `edge_why`
> // whether it could be prepared. A plane, a cylinder or a cone gets the box of its edges, as the
> // edges run between their ends and not all along their curves: on these surfaces the normal stays
> // the same along each straight line, so a face reaches no farther than its boundary does, except
> // to the apex of a cone, which the caller adds. A sphere and a torus get the box of the whole
> // surface.
> bool face_box(const Model& m, const FaceSet::Data& d, const std::vector<std::uint32_t>& edge_of,
>               const std::vector<const char*>& edge_why, const Face& face, bool geom,
>               const SurfaceGeom& g, Box3& out) {
>   if (geom && (g.kind == SurfaceKind::Sphere || g.kind == SurfaceKind::Torus)) {
>     out = box_of(g, 0.0, 0.0);
>     return out.is_finite();
>   }
>   if (!geom && face.surface < m.surfaces.size() && m.surfaces[face.surface].boxed) {
>     // A surface that is not evaluated, with the importer's box around all of it (a B-spline
>     // surface: the box of its control points).
>     out = m.surfaces[face.surface].box;
>     return out.is_finite() && out.lo.x <= out.hi.x && out.lo.y <= out.hi.y && out.lo.z <= out.hi.z;
>   }
>   if (!geom || !face.complete) {
>     return false;
>   }
>   bool any = false;
>   Box3 edges{};
>   const auto add = [&](const Box3& b) {
>     edges = any ? hull(edges, b) : b;
>     any = true;
>   };
>   for (const Loop& loop : face.loops) {
>     for (const CoEdge& ce : loop.coedges) {
>       Box3 b;
>       if (ce.edge >= m.edges.size()) {
>         return false;
>       }
>       const std::uint32_t prepared = edge_of[ce.edge];
>       if (prepared != kNoIndex && edge_why[prepared] == nullptr) {
>         // The stretch the edge covers, not its whole curve: an edge on a long ellipse is short.
>         const PEdge& pe = d.edges[prepared];
>         b = pe.pieces != kNoIndex ? d.curves[pe.pieces].box : stretch_box(pe.st);
>         const Vec3 v0 = d.vertices[pe.v0].point;
>         const Vec3 v1 = d.vertices[pe.v1].point;
>         b = hull(b, hull(Box3{v0, v0}, Box3{v1, v1}));
>         if (!b.is_finite()) {
>           return false;
>         }
>       } else if (!edge_box(m, m.edges[ce.edge], nullptr, b)) {
>         return false;
>       }
>       add(b);
>     }
>     if (loop.coedges.empty() && loop.vertex < m.vertices.size()) {
>       const Vec3 p = m.vertices[loop.vertex].point;
>       add(Box3{p, p});
>     }
>   }
>   if (!any || !edges.is_finite()) {
>     return false;
>   }
>   out = edges;
>   if (g.kind == SurfaceKind::Plane) {
>     return true;
>   }
>   // A cylinder or a cone also lies inside the band of its surface between the lowest and the
>   // highest boundary point, which is the smaller box where an edge is known only by the box of its
>   // control points. A cone face that reaches its apex with no boundary there is completed by the
>   // caller.
>   double z0 = kInf;
>   double z1 = -kInf;
>   for (int corner = 0; corner < 8; ++corner) {
>     const Vec3 p{(corner & 1) != 0 ? edges.hi.x : edges.lo.x,
>                  (corner & 2) != 0 ? edges.hi.y : edges.lo.y,
>                  (corner & 4) != 0 ? edges.hi.z : edges.lo.z};
>     const Interval h = dot(IVec3(p) - IVec3(g.frame.origin), IVec3(g.frame.z));
>     z0 = std::min(z0, h.lo());
>     z1 = std::max(z1, h.hi());
>   }
>   const Box3 band = box_of(g, z0, z1);
>   if (band.is_finite()) {
>     out = {{std::max(out.lo.x, band.lo.x), std::max(out.lo.y, band.lo.y),
>             std::max(out.lo.z, band.lo.z)},
>            {std::min(out.hi.x, band.hi.x), std::min(out.hi.y, band.hi.y),
>             std::min(out.hi.z, band.hi.z)}};
>   }
>   return true;
> }
>
> // Whether the apex of a cone belongs to the face, and how near the boundary comes to it.
> //
> // When the whole boundary lies on one side of the apex, the face lies on that half of the cone,
> // which unrolls onto a plane with the apex at its centre. The apex then belongs to the face when
> // the boundary goes around the axis an odd number of times, as a ruling from the apex then crosses
> // the boundary an odd number of times. Each edge is taken as pieces whose control points lie
> // within less than half a turn about the axis, seen from the axis: the piece then turns from its
> // first control point to its last without passing the far side. A loop that keeps clear of the
> // apex by much more than the gaps of the solid stays on one half of the cone, so one vertex of
> // each loop says which half. Maybe when a piece is not so, or when the boundary comes near the
> // apex or reaches both halves of the cone.
> struct ApexSide {
>   Tri in = Tri::Maybe;
>   double clear = 0.0;  // no point of the boundary is nearer to the apex
> };
> ApexSide apex_side(const Model& m, const FaceSet::Data& d,
>                    const std::vector<std::uint32_t>& edge_of,
>                    const std::vector<const char*>& edge_why, const Face& face, const SurfaceGeom& g,
>                    const Vec3& apex) {
>   const Frame3& f = g.frame;
>   double turn = 0.0;
>   double clear = kInf;
>   int half = 0;  // +1: every loop lies on the side of the axis's direction, -1: on the other
>   // One piece, as its control points times their weights and the weights. A piece that turns too
>   // far about the axis, or whose control points come near the apex, is cut in two.
>   struct Weighted {
>     Vec3 xyz;
>     double w = 1.0;
>   };
>   const auto angle = [&](const Vec3& p) {
>     return std::atan2(dot(p - apex, f.y), dot(p - apex, f.x));
>   };
>   const std::function<bool(const std::vector<Weighted>&, int)> piece =
>       [&](const std::vector<Weighted>& control, int depth) {
>         std::vector<Vec3> points;
>         for (const Weighted& c : control) {
>           points.push_back(c.xyz / c.w);
>         }
>         Box3 box{points[0], points[0]};
>         double size = 0.0;
>         for (const Vec3& p : points) {
>           box = hull(box, Box3{p, p});
>           size = std::max(size, norm(p));
>         }
>         box = grown(box, 1e-12 * (1.0 + size));  // the control points are rounded
>         const double first = angle(points.front());
>         double lo = 0.0;
>         double hi = 0.0;
>         double last = 0.0;
>         bool fits = box_distance(box, apex) > 0.0;
>         for (const Vec3& p : points) {
>           const Vec3 off = p - apex;
>           fits = fits && std::hypot(dot(off, f.x), dot(off, f.y)) > 1e-9 * (1.0 + norm(off));
>           last = std::remainder(angle(p) - first, 2.0 * kPi);
>           lo = std::min(lo, last);
>           hi = std::max(hi, last);
>         }
>         if (fits && hi - lo < kPi - 0.1) {
>           clear = std::min(clear, box_distance(box, apex));
>           turn += last;
>           return true;
>         }
>         if (depth >= 16) {
>           return false;
>         }
>         // De Casteljau at the middle, on the weighted points.
>         std::vector<Weighted> row = control;
>         std::vector<Weighted> left{row.front()};
>         std::vector<Weighted> right{row.back()};
>         for (std::size_t n = row.size(); n > 1; --n) {
>           for (std::size_t k = 0; k + 1 < n; ++k) {
>             row[k].xyz = 0.5 * (row[k].xyz + row[k + 1].xyz);
>             row[k].w = 0.5 * (row[k].w + row[k + 1].w);
>           }
>           left.push_back(row[0]);
>           right.push_back(row[n - 2]);
>         }
>         std::reverse(right.begin(), right.end());
>         return piece(left, depth + 1) && piece(right, depth + 1);
>       };
>   for (const Loop& loop : face.loops) {
>     if (loop.coedges.empty() || loop.coedges[0].edge >= m.edges.size()) {
>       return {};  // a loop of one vertex, as at an apex
>     }
>     const Edge& e0 = m.edges[loop.coedges[0].edge];
>     const std::uint32_t start = loop.coedges[0].reversed ? e0.v1 : e0.v0;
>     if (start >= m.vertices.size()) {
>       return {};
>     }
>     const double h = dot(m.vertices[start].point - apex, f.z);
>     const int here = h > 0.0 ? 1 : (h < 0.0 ? -1 : 0);
>     if (here == 0 || (half != 0 && here != half)) {
>       return {};
>     }
>     half = here;
>     for (const CoEdge& ce : loop.coedges) {
>       const std::uint32_t prepared = ce.edge < m.edges.size() ? edge_of[ce.edge] : kNoIndex;
>       if (prepared == kNoIndex || edge_why[prepared] != nullptr) {
>         return {};
>       }
>       const PEdge& pe = d.edges[prepared];
>       const bool along = m.edges[ce.edge].same_sense != ce.reversed;
>       const double sign = along ? 1.0 : -1.0;
>       if (pe.pieces == kNoIndex && pe.st.kind == CurveKind::Line) {
>         const double before = turn;
>         if (!piece({{start_of(pe.st).mid(), 1.0}, {end_of(pe.st).mid(), 1.0}}, 0)) {
>           return {};
>         }
>         turn = before + sign * (turn - before);
>         continue;
>       }
>       PieceCurve own;
>       const PieceCurve* curve = &own;
>       if (pe.pieces != kNoIndex) {
>         curve = &d.curves[pe.pieces];
>       } else if (add_ellipse(pe.st, own) != nullptr) {
>         return {};
>       }
>       for (const Piece& p : curve->pieces) {
>         std::vector<Weighted> control;
>         for (std::uint32_t k = p.first; k <= p.first + p.degree; ++k) {
>           control.push_back({curve->xyz[k].mid(), p.rational ? curve->w[k].mid() : 1.0});
>         }
>         const double before = turn;
>         if (!piece(control, 0)) {
>           return {};
>         }
>         turn = before + sign * (turn - before);
>       }
>     }
>   }
>   const double rounds = turn / (2.0 * kPi);
>   const double whole = std::round(rounds);
>   // Near the apex the two halves of the cone are this far apart for each mm from it.
>   const double apart = std::sin(std::atan(g.k));
>   if (!(std::fabs(rounds - whole) < 0.05) || !std::isfinite(clear) ||
>       !(100.0 * (d.info.tolerance + 1e-9 * (1.0 + clear)) < clear * apart)) {
>     return {};
>   }
>   ApexSide out;
>   out.in = std::fmod(std::fabs(whole), 2.0) == 1.0 ? Tri::Yes : Tri::No;
>   out.clear = 0.5 * clear;
>   return out;
> }
>
> // The way the loop travels along an edge at one of the edge's two ends, as a unit vector. The
> // zero vector when the edge's curve has no direction there.
> Vec3 travel(const FaceSet::Data& d, const PEdge& e, bool at_end, bool along) {
>   Vec3 t;
>   if (e.pieces != kNoIndex) {
>     t = travel_at(d.curves[e.pieces], at_end);
>   } else {
>     const Stretch& st = e.st;
>     t = st.frame.x;
>     if (st.kind != CurveKind::Line) {
>       const Dir2 at = at_end ? st.d1 : st.d0;
>       const double len = std::hypot(at.c, at.s);
>       t = (-st.a * at.s / len) * st.frame.x + (st.b * at.c / len) * st.frame.y;
>       t = t / norm(t);
>     }
>   }
>   return along ? t : -t;
> }
>
> // On a sphere and on a torus an edge is a circle or a curve in pieces.
> bool round_edges(const FaceSet::Data& d, const PFace& f) {
>   for (const TrimUse& use : f.trim) {
>     const PEdge& e = d.edges[use.edge];
>     if (e.pieces == kNoIndex && e.st.kind != CurveKind::Circle) {
>       return false;
>     }
>   }
>   return true;
> }
>
> // Working memory for side_by_nearest().
> struct NearEdges {
>   std::vector<Nearest> near;
>   std::vector<PieceTangent> ways;
> };
>
> // Is the point c of the face's surface inside the face (+1) or outside it (-1)? Told by the
> // boundary point nearest to c. The piece of the surface nearer to c than that point is free of
> // boundary and touches the boundary there, so c is on the same side of that edge as its
> // neighbourhood: inside when that is the edge's left. On a sphere this holds at any distance.
> // On a torus it holds while the piece is in one part, which it is below the distance at which a
> // ball can touch the torus in two places: the smaller of the tube's radius and the hole's. (My
> // own argument.) 0: cannot tell, or the nearest boundary point is not between `least` and `most`
> // away. `at` and `left` receive that point and the way to the edge's left there, also when c is
> // so near the edge that its side cannot be told.
> int side_by_nearest(const FaceSet::Data& d, const PFace& f, const Vec3& c, double least,
>                     double most, NearEdges& work, IVec3* at = nullptr, IVec3* left = nullptr) {
>   work.near.resize(f.trim.size());
>   work.ways.resize(f.trim.size());
>   double lo = kInf;
>   double hi = kInf;
>   for (std::size_t i = 0; i < f.trim.size(); ++i) {
>     const PEdge& e = d.edges[f.trim[i].edge];
>     work.near[i] = e.pieces == kNoIndex ? nearest_on(e.st, c)
>                                         : nearest_on(d.curves[e.pieces], c, &work.ways[i]);
>     lo = std::min(lo, work.near[i].distance.lo());
>     hi = std::min(hi, work.near[i].distance.hi());
>   }
>   if (!(lo >= least) || !(hi < most)) {
>     return 0;
>   }
>   int side = 0;
>   for (std::size_t i = 0; i < f.trim.size(); ++i) {
>     if (work.near[i].distance.lo() > hi) {
>       continue;
>     }
>     const PEdge& e = d.edges[f.trim[i].edge];
>     const IVec3& x = work.near[i].point;
>     IVec3 n;
>     if (work.near[i].where != kInside || !normal_at(f.g, x, n)) {
>       return 0;
>     }
>     IVec3 grows;
>     if (e.pieces != kNoIndex) {
>       if (!work.ways[i].only) {
>         return 0;
>       }
>       grows = work.ways[i].way;
>     } else {
>       grows = cross(IVec3(e.st.frame.z), x - IVec3(e.st.frame.origin));
>     }
>     const IVec3 to_left =
>         cross(Interval(f.sense) * n, Interval(f.trim[i].along ? 1.0 : -1.0) * grows);
>     if (at != nullptr && left != nullptr) {
>       *at = x;
>       *left = to_left;
>     }
>     const Interval s = dot(IVec3(c) - x, to_left);
>     const int now = s.lo() > 0.0 ? 1 : (s.hi() < 0.0 ? -1 : 0);
>     if (now == 0 || (side != 0 && side != now)) {
>       return 0;
>     }
>     side = now;
>   }
>   return side;
> }
>
> // A point of an edge away from its ends: the middle of an arc of a circle, or of the middle
> // piece of a curve.
> Vec3 middle_of(const FaceSet::Data& d, const PEdge& e) {
>   if (e.pieces != kNoIndex) {
>     const PieceCurve& curve = d.curves[e.pieces];
>     const auto piece = static_cast<std::uint32_t>(curve.pieces.size() / 2);
>     return point_at(curve, piece, Interval(0.5)).mid();
>   }
>   // Up to a third of a turn: half-way between the two ends. More: a quarter turn on from the
>   // start, which every such stretch holds.
>   const Stretch& st = e.st;
>   double c = st.d0.c + st.d1.c;
>   double s = st.d0.s + st.d1.s;
>   if (st.sweep != Sweep::Minor || c * c + s * s < 1.0) {
>     c = -st.d0.s;
>     s = st.d0.c;
>   }
>   return point_at(st, Interval(c), Interval(s)).mid();
> }
>
> // Sphere: finds directions from the centre whose side of the face is certain.
> bool prepare_sphere(const FaceSet::Data& d, PFace& f) {
>   if (!round_edges(d, f)) {
>     return false;
>   }
>   const Frame3& frame = f.g.frame;
>   NearEdges work;
>   for (int code = 0; code < 27; ++code) {
>     const Vec3 way{static_cast<double>(code % 3 - 1), static_cast<double>(code / 3 % 3 - 1),
>                    static_cast<double>(code / 9 - 1)};
>     const double len = norm(way);
>     if (!(len > 0.0)) {
>       continue;
>     }
>     const Vec3 c = to_world(frame, (f.g.r / len) * way);
>     const int side = side_by_nearest(d, f, c, 1e-3 * f.g.r, kInf, work);
>     if (side != 0) {
>       f.known.push_back({c, side > 0, 0});
>     }
>   }
>   return !f.known.empty();
> }
>
> // Torus, for a face that is no rectangle in the two angles: finds points on the rings of
> // face_set_data.h whose side of the face is certain. A point next to the boundary gets its side
> // from the boundary point nearest to it. From there the side is carried to a ring and around
> // it, changing with every crossing of the boundary on the way.
> bool prepare_torus_rings(const FaceSet::Data& d, PFace& f) {
>   const double big = f.g.big;
>   const double small = f.g.r;
>   // Below this distance a ball about a point of the torus cuts one piece out of it.
>   const double clear = 0.9 * std::min(small, big - small);
>   if (!round_edges(d, f) || !(clear > 0.0) || !std::isfinite(clear)) {
>     return false;
>   }
>   const double step = 0.05 * clear;
>   NearEdges work;
>   struct Seed {
>     Vec3 point;
>     bool inside = false;
>   };
>   std::vector<Seed> seeds;
>   // From a point of the boundary, a short step to either side of its edge.
>   const auto beside = [&](const IVec3& x, const IVec3& left) {
>     IVec3 unit;
>     if (!direction(left, unit)) {
>       return;
>     }
>     for (const double way : {1.0, -1.0}) {
>       const Vec3 c = foot(f.g, x.mid() + (way * step) * unit.mid()).point.mid();
>       if (const int side = side_by_nearest(d, f, c, 0.25 * step, clear, work)) {
>         seeds.push_back({c, side > 0});
>       }
>     }
>   };
>   const Vec3 start = to_world(f.g.frame, Vec3{big + small, 0.0, 0.0});
>   for (int k = 0; k < 12 && seeds.size() < 4; ++k) {
>     const Vec3 probe = ring_point(f.g, start, k % 2, k / 2);
>     if (const int side = side_by_nearest(d, f, probe, 1e-3 * small, clear, work)) {
>       seeds.push_back({probe, side > 0});
>       continue;
>     }
>     // The boundary point nearest to the probe.
>     IVec3 x;
>     IVec3 left;
>     if (side_by_nearest(d, f, probe, 0.0, kInf, work, &x, &left) != 0) {
>       beside(x, left);
>     }
>   }
>   // A small face can lie where no probe finds an edge of it nearest: from any of them the
>   // nearest boundary point is then a corner. So also beside the middle of each edge.
>   const std::size_t most_seeds = seeds.size() + 8;
>   for (std::size_t i = 0; i < f.trim.size() && seeds.size() < most_seeds; ++i) {
>     IVec3 x;
>     IVec3 left(Vec3{0.0, 0.0, 0.0});
>     side_by_nearest(d, f, middle_of(d, d.edges[f.trim[i].edge]), 0.0, kInf, work, &x, &left);
>     beside(x, left);
>   }
>   for (int ring = 0; ring < kRings; ++ring) {
>     for (const Seed& seed : seeds) {
>       const Tri odd = torus_to_ring(d, f, IVec3(seed.point), ring);
>       if (odd == Tri::Maybe) {
>         continue;
>       }
>       const auto r = static_cast<std::uint8_t>(ring);
>       const Vec3 first = ring_point(f.g, seed.point, ring, 0);
>       const bool first_inside = seed.inside != (odd == Tri::Yes);
>       f.known.push_back({first, first_inside, r});
>       // Around the ring by sixths of a turn, one way and then the other, as far as each goes.
>       int done = 0;
>       for (const int way : {1, -1}) {
>         Vec3 here = first;
>         bool inside = first_inside;
>         const int most = 5 - done;
>         for (int k = 1; k <= most; ++k) {
>           const Vec3 next = ring_point(f.g, first, ring, way * k);
>           const Tri crossed = torus_along_ring(d, f, IVec3(here), IVec3(next), ring);
>           if (crossed == Tri::Maybe) {
>             break;
>           }
>           inside = inside != (crossed == Tri::Yes);
>           f.known.push_back({next, inside, r});
>           here = next;
>           if (way > 0) {
>             ++done;
>           }
>         }
>       }
>       break;
>     }
>   }
>   return !f.known.empty();
> }
>
> // Torus: reads the face as a rectangle in the two angles. Its edges must then be circles about
> // the axis, which bound the turn about the tube, and circles about the tube's centre line, which
> // bound the turn about the axis. Which side of an edge the face is on follows from the rule that
> // a loop keeps its face on the left.
> bool prepare_torus(const FaceSet::Data& d, PFace& f) {
>   const Frame3& frame = f.g.frame;
>   const double big = f.g.big;
>   const double small = f.g.r;
>   const double slop = std::max(4.0 * d.info.tolerance, 1e-9 * (big + small));
>   int starts[2] = {0, 0};  // [0]: the turn about the axis. [1]: the turn about the tube
>   int ends[2] = {0, 0};
>   int whole[2] = {0, 0};  // edges that are whole circles, by what they bound
>   int parts[2] = {0, 0};
>   Dir2 from[2];
>   Dir2 to[2];
>   for (const TrimUse& use : f.trim) {
>     const Stretch& st = d.edges[use.edge].st;
>     if (st.kind != CurveKind::Circle) {
>       return false;
>     }
>     const Vec3 c = to_local(frame, st.frame.origin);
>     const double tilt = dot(st.frame.z, frame.z);
>     const double off = std::hypot(c.x, c.y);
>     const double go = use.along ? 1.0 : -1.0;
>     int which = 0;
>     bool start = false;
>     Dir2 at;
>     if (std::fabs(std::fabs(tilt) - 1.0) <= 1e-9 && off <= slop) {
>       which = 1;
>       at = {st.a - big, c.z};
>       if (std::fabs(std::hypot(at.c, at.s) - small) > slop) {
>         return false;
>       }
>       // Seen from outside, with the turn about the axis to the right, the tube's angle grows
>       // upwards: a face on that side of the edge starts here.
>       start = f.sense * (tilt > 0.0 ? 1.0 : -1.0) * go > 0.0;
>     } else if (std::fabs(tilt) <= 1e-9 && std::fabs(off - big) <= slop && std::fabs(c.z) <= slop &&
>                std::fabs(st.a - small) <= slop) {
>       which = 0;
>       at = {c.x, c.y};
>       const Vec3 about = rotate(frame, Vec3{-c.y / off, c.x / off, 0.0});
>       // Turning the way the circle's own axis says moves down the outside of the tube when
>       // that axis points along the turn about the torus's axis.
>       const double up = (dot(st.frame.z, about) > 0.0 ? -1.0 : 1.0) * go;
>       start = f.sense * up < 0.0;
>     } else {
>       return false;
>     }
>     (start ? from : to)[which] = at;
>     ++(start ? starts : ends)[which];
>     ++(st.sweep == Sweep::Full ? whole : parts)[which];
>   }
>   Stretch* arcs[2] = {&f.around, &f.tube};
>   for (int k = 0; k < 2; ++k) {
>     arcs[k]->sweep = Sweep::Full;
>     if (starts[k] == 0 && ends[k] == 0) {
>       continue;
>     }
>     if (starts[k] != 1 || ends[k] != 1 || !arc_between(from[k], to[k], *arcs[k])) {
>       return false;
>     }
>   }
>   // Cut in one angle only: bounded by whole circles. Cut in both: by four arcs.
>   const bool cut_around = f.around.sweep != Sweep::Full;
>   const bool cut_tube = f.tube.sweep != Sweep::Full;
>   if (cut_around && cut_tube) {
>     return whole[0] == 0 && whole[1] == 0;
>   }
>   return parts[0] == 0 && parts[1] == 0;
> }
>
> struct Builder {
>   const Model& m;
>   FaceSet::Data& d;
>   Diagnostics& diags;
>   std::vector<std::uint32_t> edge_of;  // Model::edges index -> d.edges index
>   // By d.edges index: why the edge cannot be evaluated, as words that finish the sentence "an
>   // edge of it ...". nullptr: it can.
>   std::vector<const char*> edge_why;
>   std::vector<char> vertex_bad;  // by vertex: a face around it gives no normal
>
>   // The prepared edge for a model edge, made on first use.
>   std::uint32_t edge(std::uint32_t model_edge) {
>     if (edge_of[model_edge] != kNoIndex) {
>       return edge_of[model_edge];
>     }
>     const Edge& e = m.edges[model_edge];
>     PEdge pe;
>     const char* why = nullptr;
>     if (e.curve >= m.curves.size()) {
>       why = "has no curve";
>     } else if (e.v0 >= m.vertices.size() || e.v1 >= m.vertices.size()) {
>       why = "lacks a vertex";
>     } else if (is_exact(m.curves[e.curve].kind)) {
>       if (!make_stretch(m, e, pe.st)) {
>         why = "has no length on its curve, or the curve's numbers describe none";
>       }
>     } else {
>       PieceCurve curve;
>       why = pieces_of(m, e, curve);
>       if (why == nullptr) {
>         pe.pieces = static_cast<std::uint32_t>(d.curves.size());
>         d.curves.push_back(std::move(curve));
>       }
>     }
>     if (why == nullptr) {
>       pe.v0 = e.same_sense ? e.v0 : e.v1;
>       pe.v1 = e.same_sense ? e.v1 : e.v0;
>     }
>     d.edges.push_back(pe);
>     edge_why.push_back(why);
>     edge_of[model_edge] = static_cast<std::uint32_t>(d.edges.size() - 1);
>     return edge_of[model_edge];
>   }
>
>   // Reads the loops of one face. Returns why they cannot bound an exact face, or nothing.
>   std::string read_loops(const Face& face, std::uint32_t index, std::vector<TrimUse>& uses) {
>     std::string why = face.complete ? "" : "part of its boundary could not be read";
>     const auto fails = [&why](const std::string& reason) {
>       if (why.empty()) {
>         why = reason;
>       }
>     };
>     for (const Loop& loop : face.loops) {
>       const std::size_t n = loop.coedges.size();
>       for (std::size_t i = 0; i < n; ++i) {
>         const CoEdge& ce = loop.coedges[i];
>         const CoEdge& next = loop.coedges[(i + 1) % n];
>         if (ce.edge >= m.edges.size() || next.edge >= m.edges.size()) {
>           fails("its boundary names an edge that the model does not have");
>           return why;
>         }
>         const Edge& e = m.edges[ce.edge];
>         const std::uint32_t pe = edge(ce.edge);
>         PEdge& prepared = d.edges[pe];
>         if (prepared.uses < 2) {
>           prepared.face[prepared.uses] = index;
>         }
>         prepared.uses = static_cast<std::uint8_t>(std::min(prepared.uses + 1, 255));
>         if (edge_why[pe] != nullptr) {
>           fails(std::string("an edge of it ") + edge_why[pe]);
>         }
>         uses.push_back({pe, e.same_sense != ce.reversed});
>         // The loop must be a closed chain: this edge ends where the next one starts.
>         const Edge& en = m.edges[next.edge];
>         if ((ce.reversed ? e.v0 : e.v1) != (next.reversed ? en.v1 : en.v0)) {
>           fails("its boundary is not closed");
>         }
>       }
>     }
>     return why;
>   }
>
>   // Which uses of its edges lie inside a face and bound nothing: those of a seam, and where the
>   // surface touches itself along an edge, the uses by this face that go there and back.
>   std::vector<char> inner_uses(const std::vector<TrimUse>& uses) const {
>     std::vector<char> out(uses.size(), 0);
>     std::map<std::uint32_t, std::vector<std::size_t>> open;  // not yet met by one the other way
>     for (std::size_t i = 0; i < uses.size(); ++i) {
>       const PEdge& e = d.edges[uses[i].edge];
>       out[i] = e.seam ? 1 : 0;
>       if (e.uses <= 2) {
>         continue;
>       }
>       std::vector<std::size_t>& same = open[uses[i].edge];
>       if (!same.empty() && uses[same.back()].along != uses[i].along) {
>         out[i] = out[same.back()] = 1;
>         same.pop_back();
>       } else {
>         same.push_back(i);
>       }
>     }
>     return out;
>   }
>
>   void bound_only(const Face& face, const std::string& why) {
>     diags.add(Severity::Warning, "face_set.bound_only", face.source, 0,
>               "face " + ref(face.source) + " cannot be evaluated: " + why,
>               "near this face no distance is given. Away from it results are unaffected");
>   }
>
>   // Prepares a freeform face. Returns why it cannot be evaluated, or nothing. The box is set as
>   // soon as the surface is known. `inner` is what inner_uses says, use by use.
>   std::string freeform(const Face& face, const std::vector<char>& inner, PFace& f) {
>     PatchSurface surface;
>     if (const char* why = patches_of(m, face, surface)) {
>       return std::string("its surface ") + why;
>     }
>     bool first = true;
>     for (const Control& c : surface.points) {
>       const Vec3 p{c.x / c.w, c.y / c.w, c.z / c.w};
>       f.box = first ? Box3{p, p} : hull(f.box, Box3{p, p});
>       first = false;
>     }
>     f.boxed = f.box.is_finite();
>     std::vector<BoundaryRun> runs;
>     std::size_t use = 0;
>     for (const Loop& loop : face.loops) {
>       for (const CoEdge& ce : loop.coedges) {
>         if (inner[use++] != 0) {
>           continue;
>         }
>         const Edge& e = m.edges[ce.edge];
>         const double from = ce.reversed ? e.t1 : e.t0;
>         const double to = ce.reversed ? e.t0 : e.t1;
>         runs.push_back({[this, &e, from, to](double t, Vec3& out) {
>                           return point_on(m, e, from + (to - from) * t, out) && is_finite(out);
>                         },
>                         steps_along(m, e)});
>       }
>     }
>     const auto made = std::make_shared<PatchFace>();
>     if (const char* why = made->build(std::move(surface), f.sense, runs, d.info.tolerance)) {
>       return std::string("its boundary ") + why;
>     }
>     f.box = made->box();
>     f.parts = made->boxes(64);
>     f.free = made;
>     return {};
>   }
>
>   // Adds the corners of one face to the normals of its vertices.
>   void corners(const PFace& f, const Face& face, std::vector<Vec3>& sum,
>                std::vector<double>& angle) {
>     for (const Loop& loop : face.loops) {
>       const std::size_t n = loop.coedges.size();
>       for (std::size_t i = 0; i < n; ++i) {
>         const CoEdge& in = loop.coedges[i];
>         const CoEdge& out = loop.coedges[(i + 1) % n];
>         const Edge& e_in = m.edges[in.edge];
>         const std::uint32_t v = in.reversed ? e_in.v0 : e_in.v1;
>         if (!f.exact) {
>           vertex_bad[v] = 1;
>           continue;
>         }
>         const PEdge& pin = d.edges[edge_of[in.edge]];
>         const PEdge& pout = d.edges[edge_of[out.edge]];
>         const bool along_in = e_in.same_sense != in.reversed;
>         const bool along_out = m.edges[out.edge].same_sense != out.reversed;
>         // Travelling along its stretch an edge arrives at the stretch's end and leaves from
>         // its start. Against it, the other way round.
>         const Vec3 arrive = travel(d, pin, along_in, along_in);
>         const Vec3 leave = travel(d, pout, !along_out, along_out);
>         IVec3 box;
>         if (!face_normal(f, IVec3(m.vertices[v].point), box)) {
>           vertex_bad[v] = 1;  // the apex of a cone, a point of an axis
>           continue;
>         }
>         if (!(norm(arrive) > 0.0) || !(norm(leave) > 0.0)) {
>           vertex_bad[v] = 1;  // a curve that has no direction at its end
>           continue;
>         }
>         const Vec3 normal = f.sense * box.mid();
>         const double turn = std::atan2(dot(normal, cross(arrive, leave)), dot(arrive, leave));
>         if (std::fabs(std::fabs(turn) - kPi) < 1e-6) {
>           vertex_bad[v] = 1;  // the boundary turns back on itself: no angle to speak of
>           continue;
>         }
>         sum[v] = sum[v] + (kPi - turn) * normal;
>         angle[v] += kPi - turn;
>       }
>     }
>   }
>
>   // The boxes of the edges, and the hierarchies over the faces and over each large face's edges.
>   void hierarchies() {
>     for (std::size_t i = 0; i < d.edges.size(); ++i) {
>       PEdge& e = d.edges[i];
>       e.box = Box3::everything();
>       if (edge_why[i] != nullptr) {
>         continue;
>       }
>       const Vec3 a = d.vertices[e.v0].point;
>       const Vec3 b = d.vertices[e.v1].point;
>       const Box3 curve = e.pieces == kNoIndex ? stretch_box(e.st) : d.curves[e.pieces].box;
>       e.box = hull(curve, hull(Box3{a, a}, Box3{b, b}));
>     }
>     for (PFace& f : d.faces) {
>       if (f.trim.size() > kFlatTrim) {
>         f.order.resize(f.trim.size());
>         for (std::uint32_t i = 0; i < f.order.size(); ++i) {
>           f.order[i] = i;
>         }
>         grow(f.nodes, f.order, 0, static_cast<std::uint32_t>(f.order.size()),
>              [&](std::uint32_t i) -> const Box3& { return d.edges[f.trim[i].edge].box; });
>       }
>     }
>     if (!d.exact.empty()) {
>       d.order = d.exact;
>       grow(d.nodes, d.order, 0, static_cast<std::uint32_t>(d.order.size()),
>            [&](std::uint32_t i) -> const Box3& { return d.faces[i].box; });
>     }
>   }
>
>   void run(std::uint32_t solid_index) {
>     if (solid_index >= m.solids.size()) {
>       d.info.bounds = Box3::everything();
>       d.info.unbounded = 1;
>       diags.add(Severity::Error, "face_set.unbounded", SourceRef{}, 0,
>                 "the model has no solid number " + std::to_string(solid_index),
>                 "nothing can be evaluated");
>       return;
>     }
>     const Solid& solid = m.solids[solid_index];
>     edge_of.assign(m.edges.size(), kNoIndex);
>     vertex_bad.assign(m.vertices.size(), 0);
>     d.of_model.assign(m.faces.size(), kNoIndex);
>     d.vertices.resize(m.vertices.size());
>     for (std::size_t i = 0; i < m.vertices.size(); ++i) {
>       d.vertices[i].point = m.vertices[i].point;
>     }
>     d.info.closed = !solid.shells.empty();
>     std::vector<std::vector<TrimUse>> uses;
>     std::vector<std::string> loops_why;
>     for (const Shell& shell : solid.shells) {
>       d.info.closed = d.info.closed && shell.closed;
>       for (const std::uint32_t fi : shell.faces) {
>         if (fi >= m.faces.size() || d.of_model[fi] != kNoIndex) {
>           continue;
>         }
>         const Face& face = m.faces[fi];
>         PFace f;
>         f.model_face = fi;
>         f.sense = face.same_sense ? 1.0 : -1.0;
>         const auto index = static_cast<std::uint32_t>(d.faces.size());
>         d.of_model[fi] = index;
>         uses.emplace_back();
>         loops_why.push_back(read_loops(face, index, uses.back()));
>         d.faces.push_back(f);
>       }
>     }
>     for (PEdge& e : d.edges) {
>       e.seam = e.uses == 2 && e.face[0] == e.face[1];
>     }
>     d.info.faces = static_cast<std::uint32_t>(d.faces.size());
>     d.info.model_faces = static_cast<std::uint32_t>(m.faces.size());
>
>     // What is exact, and a box for every face.
>     const double pad0 = d.info.tolerance;
>     bool any_box = false;
>     std::vector<char> is_cone(d.faces.size(), 0);
>     for (std::uint32_t index = 0; index < d.faces.size(); ++index) {
>       PFace& f = d.faces[index];
>       const Face& face = m.faces[f.model_face];
>       const bool geom = face.surface < m.surfaces.size() && prepare(m.surfaces[face.surface], f.g);
>       std::string why;
>       if (!loops_why[index].empty()) {
>         why = loops_why[index];
>       } else {
>         const std::vector<char> inner = inner_uses(uses[index]);
>         for (std::size_t i = 0; i < inner.size(); ++i) {
>           if (inner[i] == 0) {
>             f.trim.push_back(uses[index][i]);
>           }
>         }
>         if (!geom) {
>           why = freeform(face, inner, f);
>         } else if (f.g.kind == SurfaceKind::Sphere) {
>           if (!f.trim.empty() && !prepare_sphere(d, f)) {
>             why = "no point of its sphere could be placed inside or outside its boundary";
>           }
>         } else if (f.g.kind == SurfaceKind::Torus) {
>           if (!f.trim.empty() && !prepare_torus(d, f) && !prepare_torus_rings(d, f)) {
>             why = "no point of its torus could be placed inside or outside its boundary";
>           }
>         } else if (f.trim.empty()) {
>           why = "it has no boundary, so it has no end";
>         }
>       }
>       f.exact = why.empty();
>       if (!f.exact) {
>         f.trim.clear();
>         f.known.clear();
>       }
>       // A freeform face has its box already. One that cannot be evaluated may have a smaller one.
>       if (Box3 box; f.free == nullptr && face_box(m, d, edge_of, edge_why, face, geom, f.g, box)) {
>         f.box = box;
>         f.boxed = true;
>       }
>       is_cone[index] = geom && f.g.kind == SurfaceKind::Cone ? 1 : 0;
>       if (f.boxed) {
>         const Vec3 far{std::max(std::fabs(f.box.lo.x), std::fabs(f.box.hi.x)),
>                        std::max(std::fabs(f.box.lo.y), std::fabs(f.box.hi.y)),
>                        std::max(std::fabs(f.box.lo.z), std::fabs(f.box.hi.z))};
>         d.reach = std::max({d.reach, far.x, far.y, far.z});
>         // The gap, and the rounding of frames as in the slack below: the box is worked out on
>         // intervals already.
>         f.box = grown(f.box, pad0 + 64.0 * 2.3e-16 * (1.0 + std::max({far.x, far.y, far.z})));
>         d.info.bounds = any_box ? hull(d.info.bounds, f.box) : f.box;
>         any_box = true;
>       }
>       if (f.exact && !f.boxed) {
>         f.exact = false;
>         why = "no box could be put around it";
>       }
>       if (f.exact) {
>         ++d.info.exact;
>         d.info.freeform += f.free != nullptr ? 1 : 0;
>         d.exact.push_back(index);
>       } else if (f.boxed) {
>         ++d.info.bound_only;
>         d.boxes.push_back(index);
>         bound_only(face, why);
>       } else {
>         ++d.info.unbounded;
>         diags.add(Severity::Error, "face_set.unbounded", face.source, 0,
>                   "face " + ref(face.source) + " cannot be evaluated (" + why +
>                       ") and nothing says how far it reaches",
>                   "no distance to this solid is given anywhere");
>       }
>     }
>     // Twice the measured gap (docs/specs/P2.md, section 3), and the rounding of frames that
>     // are orthonormal only to the last bit.
>     d.slack = 2.0 * d.info.tolerance + 64.0 * 2.3e-16 * (1.0 + d.reach);
>
>     // A cone face may run up to the apex with no boundary there: a file need not put a vertex
>     // or an edge at the apex. The box of its edges then misses part of the face, so the box
>     // takes the apex in unless the apex is certainly outside the face. For a face that is not
>     // evaluated nothing can tell, and it is taken in.
>     for (std::uint32_t index = 0; index < d.faces.size(); ++index) {
>       PFace& f = d.faces[index];
>       if (!f.boxed || is_cone[index] == 0) {
>         continue;
>       }
>       const Vec3 apex = f.g.frame.origin - (f.g.r / f.g.k) * f.g.frame.z;
>       if (!is_finite(apex)) {
>         continue;
>       }
>       // The trim test refuses whatever lies outside the face's box, so the apex is asked about
>       // with the box that has it, and the box of the edges comes back when the answer is a
>       // certain no.
>       const double far = std::max({std::fabs(apex.x), std::fabs(apex.y), std::fabs(apex.z)});
>       const ApexSide side = apex_side(m, d, edge_of, edge_why, m.faces[f.model_face], f.g, apex);
>       if (f.exact) {
>         f.apex = side.in;
>         f.apex_clear = side.clear;
>       }
>       const Box3 band = f.box;
>       f.box = hull(f.box, grown(Box3{apex, apex}, pad0 + 64.0 * 2.3e-16 * (1.0 + far)));
>       if (side.in == Tri::No || (f.exact && in_trim(d, f, IVec3(apex)) == Tri::No)) {
>         f.box = band;
>         continue;
>       }
>       d.reach = std::max(d.reach, far);
>       d.info.bounds = hull(d.info.bounds, f.box);
>     }
>     d.slack = 2.0 * d.info.tolerance + 64.0 * 2.3e-16 * (1.0 + d.reach);
>     if (d.info.unbounded != 0 || !any_box) {
>       d.info.bounds = Box3::everything();
>     }
>
>     // The normals of the vertices.
>     std::vector<Vec3> sum(m.vertices.size());
>     std::vector<double> angle(m.vertices.size(), 0.0);
>     for (const PFace& f : d.faces) {
>       corners(f, m.faces[f.model_face], sum, angle);
>     }
>     // Where the surface touches itself a face may pass a vertex twice, and then the corners of its
>     // loops are not the corners of the face.
>     for (const PEdge& e : d.edges) {
>       for (const std::uint32_t v : {e.v0, e.v1}) {
>         if (e.uses > 2 && v != kNoIndex) {
>           vertex_bad[v] = 1;
>         }
>       }
>     }
>     for (std::size_t v = 0; v < d.vertices.size(); ++v) {
>       const double len = norm(sum[v]);
>       d.vertices[v].decided = vertex_bad[v] == 0 && angle[v] > 0.0 && len > 1e-6 * angle[v];
>       d.vertices[v].normal = inflate(IVec3(sum[v]), 1e-9 * angle[v]);
>     }
>
>     hierarchies();
>     if (!d.info.closed) {
>       diags.add(Severity::Error, "face_set.open", solid.source, 0,
>                 "solid " + ref(solid.source) + " is not closed",
>                 "it has no inside: distances to its faces are given without a sign and are "
>                 "not certified");
>     }
>   }
> };
>
> // The bytes the content id is the hash of: every number and flag an answer depends on, in the
> // order of the solid's shells, faces and loops. Numbers go in as their 64 bits, lowest byte
> // first. Vertices and edges are numbered as they are first met, so the id does not depend on
> // where they sit in the model. Changing what is written here changes every id: the tag at the
> // start is then counted up.
> class Dump {
>  public:
>   explicit Dump(const Model& m) : m_(m) {
>     for (const char c : std::string_view("fieldgeom.face_set.1")) {
>       u8(static_cast<std::uint8_t>(c));
>     }
>   }
>   Digest finish() {
>     flush();
>     return hash_.finish();
>   }
>
>   void u8(std::uint8_t v) {
>     bytes_.push_back(v);
>     if (bytes_.size() >= 65536) {
>       flush();
>     }
>   }
>   void flag(bool v) { u8(v ? 1 : 0); }
>   void u32(std::uint32_t v) {
>     for (int i = 0; i < 4; ++i) {
>       u8(static_cast<std::uint8_t>(v >> (8 * i)));
>     }
>   }
>   void f64(double v) {
>     const auto bits = std::bit_cast<std::uint64_t>(v);
>     for (int i = 0; i < 8; ++i) {
>       u8(static_cast<std::uint8_t>(bits >> (8 * i)));
>     }
>   }
>   void vec(const Vec3& v) {
>     f64(v.x);
>     f64(v.y);
>     f64(v.z);
>   }
>   void frame(const Frame3& f) {
>     vec(f.origin);
>     vec(f.x);
>     vec(f.y);
>     vec(f.z);
>   }
>
>   void solid(const Solid& s) {
>     u32(static_cast<std::uint32_t>(s.shells.size()));
>     for (const Shell& shell : s.shells) {
>       flag(shell.closed);
>       u32(static_cast<std::uint32_t>(shell.faces.size()));
>       for (const std::uint32_t fi : shell.faces) {
>         u32(fi);  // the number an answer reports for this face
>         if (!known(fi < m_.faces.size())) {
>           continue;
>         }
>         const Face& f = m_.faces[fi];
>         flag(f.same_sense);
>         flag(f.complete);
>         surface(f.surface);
>         u32(static_cast<std::uint32_t>(f.loops.size()));
>         for (const Loop& loop : f.loops) {
>           u32(static_cast<std::uint32_t>(loop.coedges.size()));
>           if (loop.coedges.empty()) {
>             vertex(loop.vertex);
>           }
>           for (const CoEdge& ce : loop.coedges) {
>             flag(ce.reversed);
>             edge(ce.edge);
>           }
>         }
>       }
>     }
>   }
>
>  private:
>   // Writes whether the thing is there at all, and says so.
>   bool known(bool there) {
>     flag(there);
>     return there;
>   }
>   // The number given to an item when it was first met. True when this is that first time.
>   bool first(std::vector<std::uint32_t>& numbers, std::uint32_t& next, std::uint32_t index) {
>     if (numbers.size() <= index) {
>       numbers.resize(static_cast<std::size_t>(index) + 1, kNoIndex);
>     }
>     const bool fresh = numbers[index] == kNoIndex;
>     if (fresh) {
>       numbers[index] = next++;
>     }
>     u32(numbers[index]);
>     flag(fresh);
>     return fresh;
>   }
>   void surface(std::uint32_t index) {
>     if (!known(index < m_.surfaces.size())) {
>       return;
>     }
>     const Surface& s = m_.surfaces[index];
>     u8(static_cast<std::uint8_t>(s.kind));
>     frame(s.frame);
>     for (const double p : s.params) {
>       f64(p);
>     }
>     flag(s.boxed);
>     if (s.boxed) {
>       vec(s.box.lo);
>       vec(s.box.hi);
>     }
>     if (is_exact(s.kind) || !is_freeform(m_, s)) {
>       return;
>     }
>     if (s.kind != SurfaceKind::BSpline) {
>       curve(m_.curves[s.curve]);
>       return;
>     }
>     const BSplineSurface& b = m_.spline_surfaces[s.spline];
>     u32(b.degree_u);
>     u32(b.degree_v);
>     u32(b.rows);
>     u32(static_cast<std::uint32_t>(b.points.size()));
>     for (const Vec3& p : b.points) {
>       vec(p);
>     }
>     for (const std::vector<double>* list : {&b.weights, &b.knots_u, &b.knots_v}) {
>       u32(static_cast<std::uint32_t>(list->size()));
>       for (const double v : *list) {
>         f64(v);
>       }
>     }
>   }
>   void vertex(std::uint32_t index) {
>     if (!known(index < m_.vertices.size())) {
>       return;
>     }
>     if (first(vertex_numbers_, next_vertex_, index)) {
>       vec(m_.vertices[index].point);
>     }
>   }
>   void edge(std::uint32_t index) {
>     if (!known(index < m_.edges.size())) {
>       return;
>     }
>     if (!first(edge_numbers_, next_edge_, index)) {
>       return;
>     }
>     const Edge& e = m_.edges[index];
>     vertex(e.v0);
>     vertex(e.v1);
>     f64(e.t0);
>     f64(e.t1);
>     flag(e.same_sense);
>     if (!known(e.curve < m_.curves.size())) {
>       return;
>     }
>     curve(m_.curves[e.curve]);
>   }
>   void curve(const Curve& c) {
>     u8(static_cast<std::uint8_t>(c.kind));
>     frame(c.frame);
>     f64(c.params[0]);
>     f64(c.params[1]);
>     if (!known(c.spline < m_.splines.size())) {
>       return;
>     }
>     const BSplineCurve& spline = m_.splines[c.spline];
>     u32(spline.degree);
>     u32(static_cast<std::uint32_t>(spline.points.size()));
>     for (const Vec3& p : spline.points) {
>       vec(p);
>     }
>     u32(static_cast<std::uint32_t>(spline.weights.size()));
>     for (const double w : spline.weights) {
>       f64(w);
>     }
>     u32(static_cast<std::uint32_t>(spline.knots.size()));
>     for (const double k : spline.knots) {
>       f64(k);
>     }
>   }
>   void flush() {
>     hash_.update(bytes_);
>     bytes_.clear();
>   }
>
>   const Model& m_;
>   Sha256 hash_;
>   std::vector<std::uint8_t> bytes_;
>   std::vector<std::uint32_t> vertex_numbers_;
>   std::vector<std::uint32_t> edge_numbers_;
>   std::uint32_t next_vertex_ = 0;
>   std::uint32_t next_edge_ = 0;
> };
>
> // The middle of the corners of a face, or false when it has none. Near the face, and on it when
> // the face is flat and its corners go round a convex outline.
> bool corner_middle(const Model& m, std::uint32_t face, Vec3& out) {
>   if (face >= m.faces.size()) {
>     return false;
>   }
>   Vec3 sum;
>   std::size_t n = 0;
>   const auto add = [&](std::uint32_t v) {
>     if (v < m.vertices.size()) {
>       sum = sum + m.vertices[v].point;
>       ++n;
>     }
>   };
>   for (const Loop& loop : m.faces[face].loops) {
>     if (loop.coedges.empty()) {
>       add(loop.vertex);
>     }
>     for (const CoEdge& ce : loop.coedges) {
>       if (ce.edge < m.edges.size()) {
>         add(ce.reversed ? m.edges[ce.edge].v1 : m.edges[ce.edge].v0);
>       }
>     }
>   }
>   if (n == 0) {
>     return false;
>   }
>   out = sum / static_cast<double>(n);
>   return true;
> }
>
> // Does the surface of a solid pass through itself? Moves away from the surface, from places on both
> // sides of it, in steps that are shorter than what is clear. So no surface is crossed on the way,
> // and in the boundary of a solid every place on it is on the same side. When two places say
> // otherwise, or a place outside the box of the solid says that it is inside, this is no such
> // boundary. Nor is it when the two places beside one point of the surface, with nothing nearer
> // than that point, are on the same side: there the surface lies on top of another piece of it,
> // or inside the material.
> class CrossingSearch {
>  public:
>   CrossingSearch(const FaceSet& set, const Model& model)
>       : set_(set), model_(model), box_(set.info().bounds) {
>     size_ = norm(box_.hi - box_.lo);
>   }
>
>   bool found(Vec3& where) {
>     for (const PFace& f : set_.data().faces) {
>       Vec3 middle;
>       if (f.free != nullptr) {
>         faces_.push_back(f.free.get());
>         leaves_ += f.free->leaves();
>       } else if (corner_middle(model_, f.model_face, middle)) {
>         exact_.push_back(middle);
>       }
>     }
>     on_faces_ = std::min<std::size_t>(96, leaves_);
>     on_exact_ = std::min<std::size_t>(96, exact_.size());
>     // The places are handed out in order, and the first one that finds a crossing counts. So the
>     // answer does not depend on the number of threads.
>     const std::size_t places = on_faces_ + on_exact_ + 48;
>     std::vector<Vec3> at(places);
>     std::atomic<std::size_t> next{0};
>     std::atomic<std::size_t> first{places};
>     const auto work = [&] {
>       for (std::size_t i = next++; i < first; i = next++) {
>         if (look(i, at[i])) {
>           std::size_t seen = first;
>           while (i < seen && !first.compare_exchange_weak(seen, i)) {
>           }
>         }
>       }
>     };
>     std::vector<std::thread> pool;
>     for (unsigned t = 1; t < std::thread::hardware_concurrency(); ++t) {
>       pool.emplace_back(work);
>     }
>     work();
>     for (std::thread& t : pool) {
>       t.join();
>     }
>     if (first < places) {
>       where = at[first];
>     }
>     return first < places;
>   }
>
>  private:
>   // The first places lie on the freeform faces, spread evenly over their leaves. The next ones are
>   // the middles of the corners of the other faces, spread evenly over those faces. The others are
>   // spread over the box. From the middles and the box the walks begin beside the surface nearest
>   // to them.
>   bool look(std::size_t i, Vec3& where) const {
>     Vec3 at;
>     Vec3 way;
>     if (i < on_faces_) {
>       std::size_t leaf = (2 * i + 1) * leaves_ / (2 * on_faces_);
>       std::size_t f = 0;
>       while (leaf >= faces_[f]->leaves()) {
>         leaf -= faces_[f++]->leaves();
>       }
>       if (!faces_[f]->middle(leaf, at, way)) {
>         return false;
>       }
>     } else {
>       Vec3 p;
>       if (i < on_faces_ + on_exact_) {
>         p = exact_[(2 * (i - on_faces_) + 1) * exact_.size() / (2 * on_exact_)];
>       } else {
>         const auto n = static_cast<double>(i - on_faces_ - on_exact_ + 1);
>         const auto part = [n](double step) { return 0.5 + n * step - std::floor(0.5 + n * step); };
>         const Vec3 d = box_.hi - box_.lo;
>         p = box_.lo + Vec3{part(0.8191725133961645) * d.x, part(0.6710436067037893) * d.y,
>                            part(0.5497004779019703) * d.z};
>       }
>       const FaceSetSample s = set_.eval(p, {true, false, false, false});
>       if (!s.has_closest) {
>         return false;
>       }
>       at = s.closest.mid();
>       const double length = norm(p - at);
>       // A middle on the surface itself: away from it is where the distance grows.
>       way = length > 0.0 ? (p - at) / length : s.gradient;
>       if (!(norm(way) > 0.5)) {
>         return false;
>       }
>     }
>     const double off = 1e-3 * size_;
>     return walk(at + off * way, where) || walk(at - off * way, where) ||
>            one_side(at, way, off, where);
>   }
>
>   // The two places `off` from `at` on either side, when nothing is nearer to them than `at`:
>   // in the boundary of a solid one is inside and the other outside. Where they are on the same
>   // side, the same is asked `off` beside `at` in four directions along the surface, so that only
>   // flat pieces that lie on top of each other count. Where a solid touches itself along a line
>   // (an edge it has there), or a round face rests on another, the places beside are nearer to the
>   // surface than `off`, and nothing is found.
>   bool one_side(const Vec3& at, const Vec3& way, double off, Vec3& where) const {
>     const auto same = [&](const Vec3& on) {
>       int sides[2] = {0, 0};
>       for (int k = 0; k < 2; ++k) {
>         const FaceSetSample s =
>             set_.eval(on + (k == 0 ? off : -off) * way, {true, false, false, false});
>         if (!s.lower_ok || !s.upper_ok || !(s.clear >= (1.0 - 1e-6) * off) ||
>             (s.sign_by != SignBy::Features && s.sign_by != SignBy::Rays)) {
>           return false;
>         }
>         sides[k] = s.value.lo() > 0.0 ? 1 : (s.value.hi() < 0.0 ? -1 : 0);
>       }
>       return sides[0] != 0 && sides[0] == sides[1];
>     };
>     if (!same(at)) {
>       return false;
>     }
>     const Vec3 a = std::fabs(way.x) < 0.6 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 1.0, 0.0};
>     const Vec3 c = cross(way, a);
>     const Vec3 t1 = c / norm(c);
>     const Vec3 t2 = cross(way, t1);
>     for (const Vec3& t : {t1, -t1, t2, -t2}) {
>       if (!same(at + off * t)) {
>         return false;
>       }
>     }
>     where = at;
>     return true;
>   }
>
>   bool walk(Vec3 p, Vec3& where) const {
>     int side = 0;
>     double most = 0.0;
>     int past = 0;
>     for (int step = 0; step < 24 && past < 2; ++step) {
>       const bool beyond = p.x < box_.lo.x || p.y < box_.lo.y || p.z < box_.lo.z ||
>                           p.x > box_.hi.x || p.y > box_.hi.y || p.z > box_.hi.z;
>       const FaceSetSample s = set_.eval(p, {true, false, false, false});
>       int here = beyond ? 1 : 0;
>       if (s.lower_ok && s.upper_ok && s.sign_by == SignBy::Features) {
>         const int says = s.value.lo() > 0.0 ? 1 : (s.value.hi() < 0.0 ? -1 : 0);
>         if (here != 0 && says == -here) {
>           where = p;
>           return true;
>         }
>         here = says != 0 ? says : here;
>       }
>       if (here != 0 && side == -here) {
>         where = p;
>         return true;
>       }
>       side = here != 0 ? here : side;
>       const Vec3 away = p - s.closest.mid();
>       const double length = norm(away);
>       if (beyond || !s.has_closest || !(length > 0.0) || !(s.clear > 1e-6 * size_)) {
>         return false;
>       }
>       // Past the place that is farthest from every face, two more looks are enough.
>       past += s.clear > 1.01 * most ? 0 : 1;
>       most = std::max(most, s.clear);
>       p = p + (0.9 * s.clear / length) * away;
>     }
>     return false;
>   }
>
>   const FaceSet& set_;
>   const Model& model_;
>   Box3 box_;
>   double size_ = 0.0;
>   std::vector<const PatchFace*> faces_;
>   std::size_t leaves_ = 0;
>   std::size_t on_faces_ = 0;
>   std::vector<Vec3> exact_;  // the middles of the corners of the other faces
>   std::size_t on_exact_ = 0;
> };
>
> // The largest gap of a face's edges and vertices, as brep::check measured them. Infinite where
> // one of them is not known.
> double face_gap(const Model& m, const ModelCheck& c, std::uint32_t face) {
>   constexpr double kUnknown = std::numeric_limits<double>::infinity();
>   if (face >= m.faces.size()) {
>     return kUnknown;
>   }
>   double gap = 0.0;
>   const auto vertex = [&](std::uint32_t v) {
>     gap = std::max(gap, v < c.vertex_gap.size() ? c.vertex_gap[v] : kUnknown);
>   };
>   for (const Loop& loop : m.faces[face].loops) {
>     if (loop.coedges.empty()) {
>       vertex(loop.vertex);
>     }
>     for (const CoEdge& ce : loop.coedges) {
>       if (ce.edge >= m.edges.size() || ce.edge >= c.edge_gap.size()) {
>         return kUnknown;
>       }
>       gap = std::max(gap, c.edge_gap[ce.edge]);
>       vertex(m.edges[ce.edge].v0);
>       vertex(m.edges[ce.edge].v1);
>     }
>   }
>   return gap;
> }
>
> }  // namespace
>
> std::shared_ptr<const FaceSet> FaceSet::build(const Model& model, std::uint32_t solid,
>                                               double tolerance, Diagnostics& diagnostics,
>                                               const FaceSetOptions& options) {
>   return build_with(model, solid, tolerance, nullptr, diagnostics, options);
> }
>
> std::shared_ptr<const FaceSet> FaceSet::build(const Model& model, std::uint32_t solid,
>                                               const ModelCheck& check, Diagnostics& diagnostics,
>                                               const FaceSetOptions& options) {
>   const double tolerance = solid < check.solids.size() ? check.solids[solid].measured_tolerance
>                                                        : check.measured_tolerance;
>   return build_with(model, solid, tolerance, &check, diagnostics, options);
> }
>
> std::shared_ptr<const FaceSet> FaceSet::build_with(const Model& model, std::uint32_t solid,
>                                                    double tolerance, const ModelCheck* check,
>                                                    Diagnostics& diagnostics,
>                                                    const FaceSetOptions& options) {
>   std::shared_ptr<FaceSet> set(new FaceSet());
>   set->data_ = std::make_unique<Data>();
>   Data& d = *set->data_;
>   d.info.tolerance = std::isfinite(tolerance) && tolerance > 0.0 ? tolerance : 0.0;
>   Builder builder{model, d, diagnostics, {}, {}, {}};
>   builder.run(solid);
>   // The gap of each face (docs/specs/P2.md, section 14): never more than the solid's largest,
>   // and that where it is not known.
>   std::vector<double> gaps(d.faces.size(), d.info.tolerance);
>   for (std::uint32_t i = 0; i < d.faces.size(); ++i) {
>     const PFace& f = d.faces[i];
>     const double g = check != nullptr ? face_gap(model, *check, f.model_face) : d.info.tolerance;
>     gaps[i] = g >= 0.0 && g < d.info.tolerance ? g : d.info.tolerance;
>     if (gaps[i] > 0.0) {
>       d.loose.push_back({gaps[i], f.boxed ? f.box : Box3::everything(), i});
>     }
>   }
>   std::stable_sort(d.loose.begin(), d.loose.end(),
>                    [](const Data::Loose& x, const Data::Loose& y) { return x.gap > y.gap; });
>   {
>     Dump dump(model);
>     dump.f64(d.info.tolerance);
>     if (solid < model.solids.size()) {
>       dump.solid(model.solids[solid]);
>     }
>     if (check != nullptr) {
>       for (const double g : gaps) {
>         dump.f64(g);
>       }
>     }
>     d.info.id = dump.finish();
>   }
>
>   // Which way round is the solid? A point outside the box of a solid is outside the solid. If
>   // the faces say it is inside, they point into the material, and every sign is turned.
>   if (d.info.closed && d.info.unbounded == 0 && !d.exact.empty() && d.info.bounds.is_finite()) {
>     const Vec3 centre = 0.5 * (d.info.bounds.lo + d.info.bounds.hi);
>     const double size = norm(d.info.bounds.hi - d.info.bounds.lo) + 1.0;
>     const Vec3 ways[4] = {
>         {0.36, 0.48, 0.8}, {-0.8, 0.36, 0.48}, {0.48, -0.8, -0.36}, {-0.6, 0.0, -0.8}};
>     for (const Vec3& way : ways) {
>       const FaceSetSample s = set->eval(centre + size * way, {true, false, true, false});
>       if (s.sign_by != SignBy::Features || !s.lower_ok || !s.upper_ok) {
>         continue;
>       }
>       if (s.value.hi() < 0.0) {
>         d.flip = -1.0;
>         d.info.inside_out = true;
>         const Solid& source = model.solids[solid];
>         diagnostics.add(Severity::Warning, "face_set.inside_out", source.source, 0,
>                         "the faces of solid " + ref(source.source) + " point into its material",
>                         "it is read the other way round, as the bounded solid");
>       }
>       break;
>     }
>     Vec3 where;
>     const bool look = options.overlap == OverlapCheck::All || d.info.freeform != 0;
>     if (look && CrossingSearch(*set, model).found(where)) {
>       d.info.crossing = true;
>       char place[96];
>       std::snprintf(place, sizeof place, "(%.6g, %.6g, %.6g)", where.x, where.y, where.z);
>       const Solid& source = model.solids[solid];
>       diagnostics.add(
>           Severity::Warning, "face_set.crossing", source.source, 0,
>           "the surface of solid " + ref(source.source) + " passes through itself, next to " + place,
>           "it is read as one body: what is inside any part of it is inside. Where parts overlap, "
>           "a point is at least as deep as its distance says");
>     }
>   }
>   return set;
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[ApexSide]] - `contains` [EXTRACTED]
- [[Builder_2]] - `contains` [EXTRACTED]
- [[CrossingSearch]] - `contains` [EXTRACTED]
- [[Dump]] - `contains` [EXTRACTED]
- [[E13 on a torus the probes are twelve fixed places and a short step to either side of the middle of every edge; found by four public NIST files where 10 small patches stayed unevaluated]] - `rationale_for` [INFERRED]
- [[E5 on a sphere or a torus a face with such edges gets its known point from the boundary point nearest to a probe; on a torus only below 0.9 of the smaller of the tube's radius and the hole's]] - `rationale_for` [INFERRED]
- [[E7 a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered]] - `rationale_for` [INFERRED]
- [[E8 an edge keeps its own reason and its face says an edge of it ...; the test on real files adds up the faces not evaluated by reason]] - `rationale_for` [INFERRED]
- [[FaceSetbuild()]] - `contains` [EXTRACTED]
- [[FaceSetbuild_with()]] - `contains` [EXTRACTED]
- [[NearEdges]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[apex_side()]] - `contains` [EXTRACTED]
- [[arc_between()]] - `contains` [EXTRACTED]
- [[atomic_2]] - `imports` [EXTRACTED]
- [[bit]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[corner_middle()]] - `contains` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[edge_box()]] - `contains` [EXTRACTED]
- [[face_box()]] - `contains` [EXTRACTED]
- [[face_gap()]] - `contains` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[grow()]] - `contains` [EXTRACTED]
- [[grown()]] - `contains` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[make_stretch()]] - `contains` [EXTRACTED]
- [[map_16]] - `imports` [EXTRACTED]
- [[middle_of()]] - `contains` [EXTRACTED]
- [[prepare_sphere()]] - `contains` [EXTRACTED]
- [[prepare_torus()]] - `contains` [EXTRACTED]
- [[prepare_torus_rings()]] - `contains` [EXTRACTED]
- [[ref()_1]] - `contains` [EXTRACTED]
- [[round_edges()]] - `contains` [EXTRACTED]
- [[side_by_nearest()]] - `contains` [EXTRACTED]
- [[string_122]] - `imports` [EXTRACTED]
- [[string_view_40]] - `imports` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[thread_4]] - `imports` [EXTRACTED]
- [[travel()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151