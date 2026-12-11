---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# bricks_build.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/bricks_build.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp) · 1,025 lines

Recent commits:

- 2026-12-10 · `bf23d964c` · GPU: building the bricks takes half the memory it took
- 2026-12-09 · `03d2f4833` · bricks: buffers grow by an eighth more than they need, and the bits of the test parts are kept
- 2026-12-09 · `7a4fac69d` · Take the bricks to the GPU a part of space at a time
- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-08 · `71b6088db` · A solid whose surface passes through itself is read as one body
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-07 · `7bd63ef99` · bricks: several solids answered as one, and a second look in float64
- 2026-12-07 · `165e0bdd0` · bricks: far fewer points left over, and each says how far the surface is at least
- 2026-12-07 · `91951d363` · bricks: built level by level in small steps, on the processor or on the graphics card
- 2026-12-07 · `e0c3e662c` · bricks: one solid as float32 cells with a stated error, on the processor and on the graphics card

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Cutting a solid into bricks: the tables, and the steps of brick_tree.h on the processor.
//
// What a cell lists. Let c be the cell's centre, H the distance from c to its corners and U an
// upper bound of the distance from c to the solid. A distance changes by at most H between c and
// any point of the cell, so a feature farther from c than U + 2 H is never the nearest one in the
// cell and is left out (the rule of docs/ARCHITECTURE.md, section 7.2).
//
// That rule alone is weak far from the solid, where many features are almost equally far. So a
// second one follows, with the eight corners of the cell. Let x be a point of the solid near c.
// Everywhere in the cell the solid is no farther than |p - x|, which is a convex function of p. A
// feature inside a convex set lies behind the plane that touches the set at its point nearest to
// c, so its distance is at least a linear function of p. Linear minus convex is smallest at a
// corner: when the feature is farther than x at all eight corners, it is farther everywhere.
// (The same holds for a round surface seen from inside, whose distance R - rho is concave.)
//
// Two more things are left out because something in the list is always at least as near:
//   a face none of whose foot points lies inside it: its edges are nearer
//   a corner when the foot on one of its edges lies between that edge's ends: the edge is nearer
// An edge stays in the list also where a face it bounds answers for the whole cell. The face
// would be at least as near if the edge lay on it, but a file's edges are off its faces by as much
// as its gaps, and the reference answers with whichever is nearer.
//
// The error bound. With u = 2^-24, every formula of brick_kernel.h was followed by hand, counting
// one u per operation and per rounded number. The distance to a feature within D of a point that is
// within H of the centre is off by less than u (70 H + 12 D), plus 12 u times a radius where one
// is subtracted directly. The worst cases are a round surface with a far axis for H, where the
// way off the axis passes through a dozen operations before it is divided by the radius, and a
// line for D. tests/bricks_test.cpp measures how much of that is used.
```

> [!abstract]- Full source (1,025 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Cutting a solid into bricks: the tables, and the steps of brick_tree.h on the processor.
> //
> // What a cell lists. Let c be the cell's centre, H the distance from c to its corners and U an
> // upper bound of the distance from c to the solid. A distance changes by at most H between c and
> // any point of the cell, so a feature farther from c than U + 2 H is never the nearest one in the
> // cell and is left out (the rule of docs/ARCHITECTURE.md, section 7.2).
> //
> // That rule alone is weak far from the solid, where many features are almost equally far. So a
> // second one follows, with the eight corners of the cell. Let x be a point of the solid near c.
> // Everywhere in the cell the solid is no farther than |p - x|, which is a convex function of p. A
> // feature inside a convex set lies behind the plane that touches the set at its point nearest to
> // c, so its distance is at least a linear function of p. Linear minus convex is smallest at a
> // corner: when the feature is farther than x at all eight corners, it is farther everywhere.
> // (The same holds for a round surface seen from inside, whose distance R - rho is concave.)
> //
> // Two more things are left out because something in the list is always at least as near:
> //   a face none of whose foot points lies inside it: its edges are nearer
> //   a corner when the foot on one of its edges lies between that edge's ends: the edge is nearer
> // An edge stays in the list also where a face it bounds answers for the whole cell. The face
> // would be at least as near if the edge lay on it, but a file's edges are off its faces by as much
> // as its gaps, and the reference answers with whichever is nearer.
> //
> // The error bound. With u = 2^-24, every formula of brick_kernel.h was followed by hand, counting
> // one u per operation and per rounded number. The distance to a feature within D of a point that is
> // within H of the centre is off by less than u (70 H + 12 D), plus 12 u times a radius where one
> // is subtracted directly. The worst cases are a round surface with a far axis for H, where the
> // way off the axis passes through a dozen operations before it is divided by the radius, and a
> // line for D. tests/bricks_test.cpp measures how much of that is used.
> #include <algorithm>
> #include <atomic>
> #include <cmath>
> #include <condition_variable>
> #include <functional>
> #include <mutex>
> #include <string>
> #include <thread>
> #include <unordered_map>
>
> #include "face_set_data.h"
> #include "fieldgeom/brep/brick_tree.h"
> #include "fieldgeom/brep/bricks.h"
> #include "patch_pieces.h"
>
> namespace fg::brep {
> namespace {
>
> using brick::kStray;
>
> // The boundary of a face as its votes need it, one entry per use in PFace::trim.
> struct Corner {
>   Vec3 left[2];  // at the start and the end of the stretch: the way into the face, or zero when
>                  // the corner cannot tell
> };
> // One short piece of an edge that is no line and no circle.
> struct Link {
>   ShortArc arc;  // arc.off infinite: nothing stands in for it, and points near its box are redone
>   bool past_start = true;  // another link goes on there
>   bool past_end = true;
>   double fat = 0.0;  // the piece and what stands in for it are within this of the segment
>   Vec3 middle;       // a point of the arc, and the way the edge runs there
>   Vec3 way;
> };
> Vec3 unit(const Vec3& v) {
>   const double len = norm(v);
>   return len > 0.0 ? v / len : Vec3{};
> }
>
> // The way an edge runs at a point of it, the way its parameter grows. Line and circle only.
> Vec3 grows_at(const Stretch& st, const Vec3& x) {
>   return st.kind == CurveKind::Line ? st.frame.x : unit(cross(st.frame.z, x - st.frame.origin));
> }
> // The way into the face from a point of its boundary.
> Vec3 left_of(const PFace& f, bool along, const Vec3& x, const Vec3& grows) {
>   IVec3 n;
>   if (!normal_at(f.g, IVec3(x), n)) {
>     return {};
>   }
>   return unit(cross(f.sense * n.mid(), (along ? 1.0 : -1.0) * grows));
> }
> bool plain(const PEdge& e) { return e.pieces == kNoIndex && e.st.kind != CurveKind::Ellipse; }
>
> // A corner x where both edges run off the same way, as where a rounding runs out. It is the nearest
> // point of the boundary only for places behind it, and they are all on one side: outside where the
> // face ends in a point there, inside where the point is cut into the face. Two places behind it
> // are asked. Zero: they cannot tell, or disagree.
> Vec3 cusp_side(const FaceSet::Data& d, const PFace& f, const Vec3& x, const Vec3& way) {
>   Tri side[2];
>   for (const int i : {0, 1}) {
>     const double back = (i == 0 ? 1e-3 : 1e-2) + 10.0 * d.info.tolerance;
>     side[i] = in_trim(d, f, foot(f.g, x - back * way).point);
>   }
>   if (side[0] != side[1] || side[0] == Tri::Maybe) {
>     return {};
>   }
>   return side[0] == Tri::No ? way : -way;
> }
>
> std::vector<Corner> corners_of(const FaceSet::Data& d, const PFace& f) {
>   std::vector<Corner> out(f.trim.size());
>   struct End {
>     std::uint32_t vertex;
>     std::uint32_t use;
>     int end;
>     Vec3 left;
>     Vec3 way;  // along the edge, away from the corner
>   };
>   std::vector<End> ends;
>   for (std::uint32_t i = 0; i < f.trim.size(); ++i) {
>     const PEdge& e = d.edges[f.trim[i].edge];
>     if (e.pieces == kNoIndex && e.st.kind != CurveKind::Line && e.st.sweep == Sweep::Full) {
>       continue;
>     }
>     for (const int end : {0, 1}) {
>       const Vec3 x = d.vertices[end == 0 ? e.v0 : e.v1].point;
>       Vec3 grows;
>       if (plain(e)) {
>         grows = grows_at(e.st, x);
>       } else if (e.pieces != kNoIndex) {
>         grows = travel_at(d.curves[e.pieces], end == 1);
>       } else {
>         const Dir2 at = end == 0 ? e.st.d0 : e.st.d1;
>         const double len = std::hypot(at.c, at.s);
>         grows = unit((-e.st.a * at.s / len) * e.st.frame.x + (e.st.b * at.c / len) * e.st.frame.y);
>       }
>       ends.push_back({end == 0 ? e.v0 : e.v1, i, end, left_of(f, f.trim[i].along, x, grows),
>                       end == 0 ? grows : -grows});
>     }
>   }
>   std::sort(ends.begin(), ends.end(), [](const End& a, const End& b) {
>     return a.vertex != b.vertex ? a.vertex < b.vertex
>                                 : (a.use != b.use ? a.use < b.use : a.end < b.end);
>   });
>   for (std::size_t i = 0; i < ends.size();) {
>     std::size_t j = i;
>     while (j < ends.size() && ends[j].vertex == ends[i].vertex) {
>       ++j;
>     }
>     // One edge arrives and one leaves: the sum of their two ways in points into the face at any
>     // corner that is not folded shut.
>     Vec3 sum;
>     if (j - i == 2 && norm(ends[i].left) > 0.5 && norm(ends[i + 1].left) > 0.5) {
>       sum = ends[i].left + ends[i + 1].left;
>       sum = norm(sum) > 1e-2 ? unit(sum)
>                              : cusp_side(d, f, d.vertices[ends[i].vertex].point,
>                                          unit(ends[i].way + ends[i + 1].way));
>     }
>     for (; i < j; ++i) {
>       out[ends[i].use].left[ends[i].end] = sum;
>     }
>   }
>   return out;
> }
>
> // How fast the normal of a surface may turn within L of a point of it, in radians per mm.
> double bend(const SurfaceGeom& g, const Vec3& x, double L) {
>   const Vec3 l = to_local(g.frame, x);
>   const double least = std::hypot(l.x, l.y) - L;
>   switch (g.kind) {
>     case SurfaceKind::Plane:
>       return 0.0;
>     case SurfaceKind::Cone:
>       return least > 0.0 ? 1.0 / least : kInf;
>     case SurfaceKind::Torus:
>       return least > 0.0 ? std::max(1.0 / g.r, 1.0 / least) : kInf;
>     default:
>       return 1.0 / g.r;
>   }
> }
>
> // An edge as a chain of links, each at most kStray off. A link is so short that the way from the
> // edge into each of its faces stays within kTurn of the one at its middle as the arc carries it
> // along. Over a length L the normal of a face turns by at most L / 2 times the bend of the face on
> // either side of the middle, the arc by half its angle and the edge by twice `turn`. The kernel
> // allows for kLooseBy, which leaves a margin.
> constexpr double kTurn = 0.2;
> std::vector<Link> chain_of(const FaceSet::Data& d, const PEdge& e) {
>   PieceCurve own;
>   const PieceCurve* curve = &own;
>   if (e.pieces != kNoIndex) {
>     curve = &d.curves[e.pieces];
>   } else if (add_ellipse(e.st, own) != nullptr) {
>     own = PieceCurve{};
>   }
>   std::vector<Link> out;
>   if (curve->pieces.empty()) {  // nothing to stand in for it: near its box every point is redone
>     Link all;
>     all.arc.off = kInf;
>     all.arc.box = e.box;
>     out.push_back(all);
>     return out;
>   }
>   const auto cut = [&](const auto& again, std::uint32_t piece, double t0, double t1,
>                        int depth) -> void {
>     Link k;
>     k.arc = short_arc(*curve, piece, t0, t1, 0.5 * kStray);
>     const Vec3 chord = k.arc.to - k.arc.from;
>     const double len = norm(chord);
>     const double R = k.arc.radius;
>     bool good = k.arc.off <= kStray;
>     if (good) {
>       k.way = chord / len;
>       k.middle = k.arc.from + 0.5 * chord;
>       double angle = 0.0;
>       if (R > 0.0) {
>         const double sag = R - std::sqrt(std::max(0.0, R * R - 0.25 * len * len));
>         k.middle = k.middle + sag * unit(k.middle - k.arc.centre);
>         k.fat = sag;
>         angle = 1.05 * len / R;
>       }
>       k.fat += k.arc.off;
>       const double L = len * std::sqrt(1.0 + k.arc.turn * k.arc.turn);
>       for (std::uint8_t i = 0; i < std::min<std::uint8_t>(e.uses, 2); ++i) {
>         const PFace& f = d.faces[e.face[i]];
>         // A freeform face is not told apart here, so it asks nothing of a link.
>         const double by = f.exact && f.free == nullptr ? 0.6 * L * bend(f.g, k.middle, L) : 0.0;
>         good = good && by + 0.5 * angle + 2.0 * k.arc.turn <= kTurn;
>       }
>     }
>     // A part with no length is never cut: it stays a box.
>     const Vec3 size = k.arc.box.hi - k.arc.box.lo;
>     if (!good && depth < 12 && norm(size) > 1e-6) {
>       const double middle = 0.5 * (t0 + t1);
>       again(again, piece, t0, middle, depth + 1);
>       again(again, piece, middle, t1, depth + 1);
>       return;
>     }
>     if (!good) {
>       k.arc.off = kInf;
>     }
>     out.push_back(k);
>   };
>   for (std::uint32_t i = 0; i < curve->pieces.size(); ++i) {
>     cut(cut, i, 0.0, 1.0, 0);
>   }
>   if (!out.empty() && !(e.pieces == kNoIndex && e.st.sweep == Sweep::Full)) {
>     out.front().past_start = false;
>     out.back().past_end = false;
>   }
>   return out;
> }
>
> brick::P<double> flat(const Vec3& v) { return {v.x, v.y, v.z}; }
>
> // Fills the tables. Everything in them is relative to the centre of the cube.
> class Filler {
>  public:
>   Filler(const FaceSet::Data& d, const Vec3& mid, brick::Tables& t) : d_(d), mid_(mid), t_(t) {}
>
>   void all() {
>     first_.assign(d_.edges.size(), kNoIndex);
>     chains_.resize(d_.edges.size());
>     for (const std::uint32_t index : d_.exact) {
>       for (const TrimUse& u : d_.faces[index].trim) {
>         if (first_[u.edge] == kNoIndex) {
>           edge(u.edge);
>         }
>       }
>     }
>     Points points;
>     for (std::uint32_t i = 0; i < d_.edges.size(); ++i) {
>       if (first_[i] != kNoIndex) {
>         edge_entries(i, points);
>       }
>     }
>     for (const Point& p : points.all) {
>       t_.entries.push_back(point(p));
>     }
>     for (const std::uint32_t index : d_.exact) {
>       const PFace& f = d_.faces[index];
>       if (f.free == nullptr) {
>         face(f);
>       }
>       if (f.free != nullptr) {
>         freeform(f);
>       }
>     }
>     t_.pieces = std::move(pieces_.all);
>     t_.piece_tree = std::move(pieces_.tree);
>     t_.trim_sides = std::move(pieces_.sides);
>     t_.trim_nodes = std::move(pieces_.nodes);
>     for (const std::uint32_t index : d_.boxes) {
>       t_.entries.push_back(
>           use(box(brick::kDark, d_.faces[index].box), {}, d_.faces[index].model_face));
>     }
>     for (std::uint32_t i = 0; i < t_.faces.size(); ++i) {
>       const std::uint32_t name = t_.faces[i].name;
>       t_.face_at.resize(std::max<std::size_t>(t_.face_at.size(), name + 1U), brick::kNoFace);
>       t_.face_at[name] = i;
>     }
>     for_float32();
>   }
>
>  private:
>   // The end of an edge, and the curves that end there (curve << 1 | which end).
>   struct Point {
>     Vec3 x;
>     Vec3 normal;
>     std::uint32_t name;
>     std::vector<std::uint32_t> by;
>   };
>   struct Points {
>     std::vector<Point> all;
>     std::unordered_map<std::uint32_t, std::vector<std::size_t>> at;  // by vertex
>
>     void add(std::uint32_t vertex, const Vec3& x, const Vec3& normal, std::uint32_t name,
>              std::uint32_t by) {
>       std::vector<std::size_t>& here = at[vertex];
>       auto same = std::find_if(here.begin(), here.end(),
>                                [&](std::size_t i) { return norm(all[i].x - x) < brick::kSame; });
>       if (same == here.end()) {
>         here.push_back(all.size());
>         all.push_back({x, normal, name, {}});
>         same = here.end() - 1;
>       }
>       if (by != kNoIndex) {
>         all[*same].by.push_back(by);
>       }
>     }
>   };
>
>   std::uint32_t add(brick::CurveT<double> k, const Box3& b) {
>     k.lo = flat(b.lo - mid_);
>     k.hi = flat(b.hi - mid_);
>     t_.curves.push_back(k);
>     return static_cast<std::uint32_t>(t_.curves.size() - 1);
>   }
>   std::uint32_t box(std::uint32_t kind, const Box3& b) {
>     brick::CurveT<double> k{};
>     k.kind = kind;
>     return add(k, b);
>   }
>   std::uint32_t use(std::uint32_t curve, const Vec3& n, std::uint32_t name) {
>     brick::UseT<double> u{};
>     u.n = flat(n);
>     u.curve = curve;
>     u.name = name;
>     t_.uses.push_back(u);
>     return static_cast<std::uint32_t>(t_.uses.size() - 1);
>   }
>   std::uint32_t point(const Point& p) {
>     brick::CurveT<double> k{};
>     k.kind = brick::kPoint;
>     k.o = flat(p.x - mid_);
>     const std::uint32_t at = use(add(k, {p.x, p.x}), p.normal, p.name);
>     t_.uses[at].by = static_cast<std::uint32_t>(t_.ends.size());
>     t_.uses[at].by_count = static_cast<std::uint32_t>(p.by.size());
>     t_.ends.insert(t_.ends.end(), p.by.begin(), p.by.end());
>     return at;
>   }
>
>   static bool has_ends(const PEdge& e) {
>     return e.pieces != kNoIndex || e.st.kind == CurveKind::Line || e.st.sweep != Sweep::Full;
>   }
>   Vec3 end_point(const PEdge& e, int end) const {
>     if (e.pieces != kNoIndex) {
>       const PieceCurve& c = d_.curves[e.pieces];
>       return (end == 0 ? start_of(c) : end_of(c)).mid();
>     }
>     return (end == 0 ? start_of(e.st) : end_of(e.st)).mid();
>   }
>
>   // The curves of an edge.
>   void edge(std::uint32_t index) {
>     const PEdge& e = d_.edges[index];
>     first_[index] = static_cast<std::uint32_t>(t_.curves.size());
>     if (!plain(e)) {
>       chains_[index] = chain_of(d_, e);
>       for (const Link& k : chains_[index]) {
>         link(k);
>       }
>       return;
>     }
>     const Stretch& st = e.st;
>     brick::CurveT<double> k{};
>     if (st.kind == CurveKind::Line) {
>       k.kind = brick::kLine;
>       k.o = flat(st.frame.origin + st.t0 * st.frame.x - mid_);
>       k.z = flat(st.frame.x);
>       k.len = st.t1 - st.t0;
>     } else {
>       k.kind = brick::kCircle;
>       k.flags = st.sweep == Sweep::Full    ? 0U
>                 : st.sweep == Sweep::Minor ? static_cast<std::uint32_t>(brick::kArcMinor)
>                 : st.sweep == Sweep::Half  ? static_cast<std::uint32_t>(brick::kArcHalf)
>                                            : static_cast<std::uint32_t>(brick::kArcMajor);
>       k.o = flat(st.frame.origin - mid_);
>       k.z = flat(st.frame.z);
>       k.radius = st.a;
>       const auto way = [&](const Dir2& t) { return unit(t.c * st.frame.x + t.s * st.frame.y); };
>       const Vec3 centre = st.frame.origin - mid_;
>       k.n0 = flat(cross(st.frame.z, way(st.d0)));
>       k.v0 = flat(centre + st.a * way(st.d0));
>       k.n1 = flat(cross(way(st.d1), st.frame.z));
>       k.v1 = flat(centre + st.a * way(st.d1));
>     }
>     add(k, e.box);
>   }
>   void link(const Link& l) {
>     if (!(l.arc.off < kInf)) {
>       box(brick::kRedo, l.arc.box);
>       return;
>     }
>     brick::CurveT<double> k{};
>     k.flags = brick::kLoose | (l.past_start ? brick::kPastStart : 0U) |
>               (l.past_end ? brick::kPastEnd : 0U);
>     k.fat = l.fat;
>     k.off = l.arc.off;
>     k.v0 = flat(l.arc.from - mid_);
>     k.v1 = flat(l.arc.to - mid_);
>     if (l.arc.radius > 0.0) {
>       k.kind = brick::kCircle;
>       k.flags |= brick::kArcMinor;
>       k.o = flat(l.arc.centre - mid_);
>       k.z = flat(l.arc.axis);
>       k.radius = l.arc.radius;
>       k.n0 = flat(cross(l.arc.axis, unit(l.arc.from - l.arc.centre)));
>       k.n1 = flat(cross(unit(l.arc.to - l.arc.centre), l.arc.axis));
>     } else {
>       k.kind = brick::kLine;
>       k.o = k.v0;
>       k.z = flat(unit(l.arc.to - l.arc.from));
>       k.len = norm(l.arc.to - l.arc.from);
>     }
>     add(k, l.arc.box);
>   }
>
>   // The stored normal of a line or circle, from what `across` says at a point of it.
>   template <class Across>
>   static Vec3 normal_of(const Stretch& st, const Across& across) {
>     if (st.kind == CurveKind::Line) {
>       return across(st.frame.origin + (0.5 * (st.t0 + st.t1)) * st.frame.x);
>     }
>     // A circle on one of the five surfaces is a place where the surface keeps its angle to the
>     // circle's axis. Where it does not, two places of the circle tell different things.
>     const auto turned = [&](const Dir2& t) {
>       const Vec3 r = unit(t.c * st.frame.x + t.s * st.frame.y);
>       const Vec3 n = across(st.frame.origin + st.a * r);
>       return Vec3{dot(n, r), dot(n, st.frame.z), norm(n)};
>     };
>     const Vec3 one = turned(st.d0);
>     const Vec3 two = turned({-st.d0.s, st.d0.c});
>     const bool steady =
>         norm(one - two) < 1e-5 && std::fabs(std::hypot(one.x, one.y) - one.z) < 1e-5;
>     return steady ? Vec3{one.x, one.y, 0.0} : Vec3{};
>   }
>
>   // An edge and its ends as entries of a cell.
>   void edge_entries(std::uint32_t index, Points& points) {
>     const PEdge& e = d_.edges[index];
>     const std::uint32_t name = d_.faces[e.face[0]].model_face;
>     const auto across = [&](const Vec3& x) {
>       if (e.uses != 2 || e.seam) {
>         return Vec3{};
>       }
>       const PFace& a = d_.faces[e.face[0]];
>       const PFace& b = d_.faces[e.face[1]];
>       IVec3 na;
>       IVec3 nb;
>       if (!a.exact || !b.exact || !face_normal(a, IVec3(x), na) || !face_normal(b, IVec3(x), nb)) {
>         return Vec3{};
>       }
>       return (d_.flip * a.sense) * na.mid() + (d_.flip * b.sense) * nb.mid();
>     };
>     if (plain(e)) {
>       t_.entries.push_back(use(first_[index], normal_of(e.st, across), name));
>     }
>     // A link has no normal here: where it is the nearest thing, it does not tell the side. The
>     // nearest point of the chain is not the nearest point of the edge, and how far the two may be
>     // apart is not bounded.
>     for (std::uint32_t i = 0; i < chains_[index].size(); ++i) {
>       t_.entries.push_back(use(first_[index] + i, {}, name));
>     }
>     for (const int end : {0, 1}) {
>       if (has_ends(e)) {
>         const PVertex& v = d_.vertices[end == 0 ? e.v0 : e.v1];
>         points.add(end == 0 ? e.v0 : e.v1, end_point(e, end),
>                    v.decided ? d_.flip * unit(v.normal.mid()) : Vec3{}, name,
>                    plain(e) ? first_[index] << 1 | static_cast<std::uint32_t>(end) : kNoIndex);
>       }
>     }
>   }
>
>   void face(const PFace& f) {
>     const SurfaceGeom& g = f.g;
>     brick::FaceT<double> o{};
>     o.name = f.model_face;
>     o.sense = d_.flip * f.sense;
>     o.lo = flat(f.box.lo - mid_);
>     o.hi = flat(f.box.hi - mid_);
>     o.z = flat(g.frame.z);
>     o.r = g.r;
>     o.big = g.big;
>     // Along a plane or an axis the origin may lie anywhere. The nearest place keeps numbers small.
>     Vec3 at = g.frame.origin - mid_;
>     const double up = dot(at, g.frame.z);
>     switch (g.kind) {
>       case SurfaceKind::Plane:
>         o.kind = brick::kPlane;
>         at = up * g.frame.z;
>         break;
>       case SurfaceKind::Cylinder:
>         o.kind = brick::kCylinder;
>         at = at - up * g.frame.z;
>         break;
>       case SurfaceKind::Sphere:
>         o.kind = brick::kSphere;
>         break;
>       case SurfaceKind::Cone:
>         o.kind = brick::kCone;
>         o.c1 = 1.0 / std::sqrt(1.0 + g.k * g.k);
>         o.s1 = g.k * o.c1;
>         o.tip = g.r / g.k * o.c1;
>         break;
>       default:
>         o.kind = brick::kTorus;
>         break;
>     }
>     o.o = flat(at);
>     const std::vector<Corner> corners = corners_of(d_, f);
>     const auto first = static_cast<std::uint32_t>(t_.uses.size());
>     Points points;
>     for (std::uint32_t i = 0; i < f.trim.size(); ++i) {
>       const bool along = f.trim[i].along;
>       const std::uint32_t index = f.trim[i].edge;
>       const PEdge& e = d_.edges[index];
>       if (plain(e)) {
>         use(first_[index],
>             normal_of(e.st, [&](const Vec3& x) { return left_of(f, along, x, grows_at(e.st, x)); }),
>             0);
>       }
>       // What the nearest point x' of a link says is what a point x of the edge says that lies
>       // within `off` of x' on the same part of the edge: the two ways into the face are within
>       // kTurn of each other, and the two points within `off`, which tauA holds. And x is at most
>       // 2 off farther from the foot than the nearest point of the whole boundary, so both tell the
>       // same side unless two pieces of the boundary pass that close to each other, and then the
>       // votes disagree and the point is redone.
>       for (std::uint32_t k = 0; k < chains_[index].size(); ++k) {
>         const Link& l = chains_[index][k];
>         Vec3 n;
>         if (l.arc.off < kInf) {
>           n = left_of(f, along, l.middle, l.way);
>           if (l.arc.radius > 0.0) {
>             n = {dot(n, unit(l.middle - l.arc.centre)), dot(n, l.arc.axis), 0.0};
>           }
>         }
>         use(first_[index] + k, n, 0);
>       }
>       for (const int end : {0, 1}) {
>         if (has_ends(e)) {
>           points.add(end == 0 ? e.v0 : e.v1, end_point(e, end), corners[i].left[end], 0,
>                      plain(e) ? first_[index] << 1 | static_cast<std::uint32_t>(end) : kNoIndex);
>         }
>       }
>     }
>     for (const Point& p : points.all) {
>       point(p);
>     }
>     o.first = first;
>     o.count = static_cast<std::uint32_t>(t_.uses.size()) - first;
>     t_.faces.push_back(o);
>     if (g.kind == SurfaceKind::Cone) {
>       tip(f, o.sense);
>     }
>   }
>
>   // A freeform face is a set of pieces. What no piece stands for is a box: where that may be
>   // nearest, the reference is asked.
>   void freeform(const PFace& f) {
>     cut_into_pieces(*f.free, d_.flip * f.sense, mid_, norm(d_.info.bounds.hi - d_.info.bounds.lo),
>                     pieces_);
>     for (const PartOfFace& p : pieces_.parts) {
>       const std::uint32_t k = box(brick::kPatch, p.box);
>       t_.curves[k].off = p.error + brick::kPatchSlope;
>       const std::uint32_t at = use(k, {}, f.model_face);
>       t_.uses[at].by = p.tree;
>       t_.entries.push_back(at);
>     }
>     for (const Box3& part : pieces_.rest) {
>       t_.entries.push_back(use(box(brick::kRedo, part), {}, f.model_face));
>     }
>   }
>
>   // The tip of a cone, when it is a point of the face. When that cannot be told, points near it
>   // are redone.
>   void tip(const PFace& f, double sense) {
>     const Vec3 x = f.g.frame.origin - (f.g.r / f.g.k) * f.g.frame.z;
>     const Tri in = in_trim(d_, f, IVec3(x));
>     if (in == Tri::Yes || (in == Tri::Maybe && box_distance(f.box, x) <= 0.0)) {
>       const Vec3 n = in == Tri::Yes ? (-sense) * f.g.frame.z : Vec3{};
>       t_.entries.push_back(point({x, n, f.model_face, {}}));
>     } else if (in == Tri::Maybe) {
>       t_.entries.push_back(use(box(brick::kRedo, {x, x}), {}, f.model_face));
>     }
>   }
>
>   static brick::P<float> low(const brick::P<double>& v) { return brick::low(v); }
>   // What the arithmetic may be off with numbers as large as `size`: 32 roundings of them.
>   template <class R>
>   R error(double size) const {
>     const double step = sizeof(R) == 4 ? 0x1p-24 : 0x1p-53;
>     return static_cast<R>(32.0 * step * (size + 2.0 * t_.plan.half) +
>                           (sizeof(R) == 4 ? t_.plan.eps : 0.0));
>   }
>   void for_float32() {
>     const auto f32 = [](double v) { return static_cast<float>(v); };
>     for (brick::FaceT<double>& f : t_.faces) {
>       const double size = brick::norm(f.o) + f.r + f.big;
>       f.err = error<double>(size);
>       t_.faces32.push_back({low(f.o), low(f.z), low(f.lo), low(f.hi), f32(f.r), f32(f.big),
>                             f32(f.c1), f32(f.s1), f32(f.tip), f32(f.sense), error<float>(size),
>                             f.kind, f.name, f.first, f.count});
>     }
>     for (brick::CurveT<double>& k : t_.curves) {
>       const double size = brick::norm(k.o) + k.radius + k.len;
>       k.err = error<double>(size);
>       t_.curves32.push_back({low(k.o), low(k.z), low(k.n0), low(k.v0), low(k.n1), low(k.v1),
>                              low(k.lo), low(k.hi), f32(k.radius), f32(k.len), f32(k.fat),
>                              f32(k.off), error<float>(size), k.kind, k.flags});
>     }
>     for (const brick::UseT<double>& u : t_.uses) {
>       t_.uses32.push_back({low(u.n), u.curve, u.name, u.by, u.by_count});
>     }
>   }
>
>   const FaceSet::Data& d_;
>   Vec3 mid_;
>   brick::Tables& t_;
>   Pieces pieces_;
>   std::vector<std::uint32_t> first_;       // by edge: its first curve
>   std::vector<std::vector<Link>> chains_;  // by edge: empty for a line or a circle
> };
>
> // Runs the steps of brick_tree.h on the processor's threads.
> class OnThreads {
>  public:
>   static constexpr std::uint64_t kFaces = 1U << 20;  // at once (brick_tree.h)
>   template <class T>
>   class Array {
>    public:
>     explicit Array(OnThreads&) {}
>     T* data() { return v_.data(); }
>     const T* data() const { return v_.data(); }
>     T* resize(std::size_t n) { return grow(n); }
>     // The old and the new are held at once while it moves, so it grows by an eighth more than it
>     // needs, not by what the library would take (plans/P6.md, item 3).
>     T* grow(std::size_t n) {
>       if (n > v_.size()) {
>         if (n > v_.capacity()) {
>           v_.reserve(std::max(n, v_.capacity() + v_.capacity() / 8));
>         }
>         v_.resize(n);
>       }
>       return v_.data();
>     }
>     std::vector<T>& all() { return v_; }
>
>    private:
>     std::vector<T> v_;
>   };
>
>   explicit OnThreads(unsigned threads) {
>     for (unsigned i = 1; i < threads; ++i) {
>       pool_.emplace_back([this] { wait_for_work(); });
>     }
>   }
>   OnThreads(const OnThreads&) = delete;
>   OnThreads& operator=(const OnThreads&) = delete;
>   ~OnThreads() {
>     {
>       const std::lock_guard lock(mutex_);
>       stop_ = true;
>     }
>     start_.notify_all();
>     for (std::thread& t : pool_) {
>       t.join();
>     }
>   }
>
>   template <class F>
>   void operator()(std::uint32_t n, const F& f) {
>     const std::uint32_t grain =
>         std::max<std::uint32_t>(1, n / (16 * static_cast<std::uint32_t>(pool_.size() + 1)));
>     std::atomic<std::uint64_t> next{0};
>     const auto work = [&] {
>       for (std::uint64_t at = next.fetch_add(grain); at < n; at = next.fetch_add(grain)) {
>         for (std::uint64_t i = at; i < std::min<std::uint64_t>(n, at + grain); ++i) {
>           f(static_cast<std::uint32_t>(i));
>         }
>       }
>     };
>     if (pool_.empty() || n < 2) {
>       work();
>       return;
>     }
>     const std::function<void()> job = work;
>     {
>       const std::lock_guard lock(mutex_);
>       job_ = &job;
>       busy_ = pool_.size();
>       ++round_;
>     }
>     start_.notify_all();
>     work();
>     std::unique_lock lock(mutex_);
>     done_.wait(lock, [&] { return busy_ == 0; });
>   }
>
>   template <class T>
>   T read(const T* at) const {
>     return *at;
>   }
>   template <class T>
>   std::vector<T> copy(const T* at, std::size_t n) const {
>     return std::vector<T>(at, at + n);
>   }
>   template <class T>
>   const T* put(Array<T>& to, const std::vector<T>& from) const {
>     to.all() = from;
>     return to.data();
>   }
>   bool ok() const { return why_.empty(); }
>   void fail(const std::string& why) { why_ = why; }
>
>  private:
>   void wait_for_work() {
>     std::uint64_t seen = 0;
>     std::unique_lock lock(mutex_);
>     while (true) {
>       start_.wait(lock, [&] { return stop_ || round_ != seen; });
>       if (stop_) {
>         return;
>       }
>       seen = round_;
>       const std::function<void()>* job = job_;
>       lock.unlock();
>       (*job)();
>       lock.lock();
>       if (--busy_ == 0) {
>         done_.notify_one();
>       }
>     }
>   }
>
>   std::vector<std::thread> pool_;
>   std::mutex mutex_;
>   std::condition_variable start_;
>   std::condition_variable done_;
>   const std::function<void()>* job_ = nullptr;
>   std::uint64_t round_ = 0;
>   std::size_t busy_ = 0;
>   bool stop_ = false;
>   std::string why_;
> };
>
> brick::Patches patches_of(const brick::Tables& t) {
>   brick::Patches o = t.view.patches;
>   o.pieces = t.pieces.data();
>   o.tree = t.piece_tree.data();
>   o.sides = t.trim_sides.data();
>   o.nodes = t.trim_nodes.data();
>   return o;
> }
>
> }  // namespace
>
> std::shared_ptr<const brick::Tables> brick_tables(const FaceSet& set, const BrickOptions& options) {
>   const FaceSet::Data& d = set.data();
>   // Where the surface passes through itself the nearest face does not tell the side.
>   if (!d.info.closed || d.info.crossing || d.info.unbounded != 0 || d.exact.empty() ||
>       !d.info.bounds.is_finite()) {
>     return nullptr;
>   }
>   auto out = std::make_shared<brick::Tables>();
>   const Vec3 size = d.info.bounds.hi - d.info.bounds.lo;
>   const double side = std::max({size.x, size.y, size.z}) * (1.0 + 2.0 * options.margin);
>   const Vec3 mid = 0.5 * (d.info.bounds.lo + d.info.bounds.hi);
>   brick::Plan& plan = out->plan;
>   plan.mid = flat(mid);
>   plan.half = 0.5 * side;
>   plan.most_error = options.most_error;
>   plan.far_error = options.far_error;
>   plan.worth = options.worth;
>   plan.tolerance = d.info.tolerance;
>   plan.slack = d.slack;
>   plan.eps = 1e-9 * (1.0 + d.reach);
>   plan.entries = options.entries;
>   plan.most_cells = options.cells;
>   plan.deepest = std::clamp(options.deepest, 2, brick::kLevels);
>   plan.same = static_cast<float>(std::max(brick::kSame, 1e-6 * side));
>   Filler(d, mid, *out).all();
>   brick::View& v = out->view;
>   v.x = mid.x - plan.half;
>   v.y = mid.y - plan.half;
>   v.z = mid.z - plan.half;
>   v.scale = static_cast<double>(1U << brick::kLevels) / side;
>   v.allow = static_cast<float>(options.allow);
>   v.slack = static_cast<float>(d.slack);
>   v.patches = {nullptr, nullptr, nullptr, nullptr,
>                mid.x,   mid.y,   mid.z,   static_cast<float>(1e-6 * side)};
>   return out;
> }
>
> std::shared_ptr<const Bricks> build_bricks(std::shared_ptr<const FaceSet> set,
>                                            const BrickOptions& options) {
>   const auto tables = brick_tables(*set, options);
>   if (tables == nullptr) {
>     return nullptr;
>   }
>   OnThreads run(std::max(1U, options.threads));
>   brick::Tree<OnThreads> tree(run);
>   auto out = std::make_shared<Bricks>();
>   build_all(run, *tables, patches_of(*tables), tree, out->shape);
>   if (!run.ok()) {
>     return nullptr;
>   }
>   out->set = std::move(set);
>   out->slack = tables->plan.slack;
>   out->grid = std::move(tree.grid.all());
>   out->nodes = std::move(tree.nodes.all());
>   out->cells = std::move(tree.cells.all());
>   out->words = std::move(tree.words.all());
>   out->tables = tables;
>   out->fine = std::make_shared<brick::Fine>(fine_of(
>       *tables,
>       {tables->faces.data(), tables->curves.data(), tables->uses.data(), tables->ends.data()},
>       tables->face_at.data()));
>   return out;
> }
>
> namespace {
>
> // Where the words of each brick end. They are laid out in the order of the bricks, which
> // build_tree() keeps. Empty when they are not.
> std::vector<std::uint32_t> word_ends(const Bricks& whole) {
>   std::vector<std::uint32_t> end(whole.cells.size(), 0);
>   auto next = static_cast<std::uint32_t>(whole.words.size());
>   for (std::size_t c = whole.cells.size(); c-- > 0;) {
>     const brick::Cell& cell = whole.cells[c];
>     if (cell.side == brick::kAllRedo) {
>       continue;  // it has none: `first` is a reason
>     }
>     if (cell.first > next) {
>       return {};
>     }
>     end[c] = next;
>     next = cell.first;
>   }
>   return end;
> }
>
> bool can_split(const Bricks& whole, int level) {
>   const int grid = whole.shape.grid_level;
>   return level >= 1 && level <= grid && whole.nodes.size() >= 8 &&
>          whole.grid.size() == (std::size_t{1} << (3 * grid));
> }
>
> // The entry of the octree for a part: the eight of the whole cube are the first of the nodes.
> std::uint32_t entry_of(const Bricks& whole, int level, std::size_t part) {
>   const auto mask = static_cast<std::uint32_t>((1U << level) - 1U);
>   const auto px = static_cast<std::uint32_t>(part) & mask;
>   const auto py = static_cast<std::uint32_t>(part >> level) & mask;
>   const auto pz = static_cast<std::uint32_t>(part >> (2 * level)) & mask;
>   std::uint32_t at = 0;
>   for (int shift = level - 1; shift >= 0; --shift) {
>     at = whole.nodes[at + (((pz >> shift) & 1U) << 2 | ((py >> shift) & 1U) << 1 |
>                            ((px >> shift) & 1U))];
>     if ((at & brick::kLeafBit) != 0U) {
>       break;  // a brick larger than the part
>     }
>   }
>   return at;
> }
>
> }  // namespace
>
> std::int64_t part_of(const Bricks& whole, int level, const Vec3& p) {
>   const brick::View& v = whole.shape;
>   const double fx = (p.x - v.x) * v.scale;
>   const double fy = (p.y - v.y) * v.scale;
>   const double fz = (p.z - v.z) * v.scale;
>   const double top = static_cast<double>(1U << brick::kLevels);
>   if (!(fx >= 0.0 && fy >= 0.0 && fz >= 0.0 && fx < top && fy < top && fz < top)) {
>     return -1;
>   }
>   const int shift = brick::kLevels - level;
>   const auto x = static_cast<std::int64_t>(static_cast<std::uint32_t>(fx) >> shift);
>   const auto y = static_cast<std::int64_t>(static_cast<std::uint32_t>(fy) >> shift);
>   const auto z = static_cast<std::int64_t>(static_cast<std::uint32_t>(fz) >> shift);
>   return (((z << level) | y) << level) | x;
> }
>
> Bricks part_bricks(const Bricks& whole, int level, std::size_t part) {
>   Bricks b;
>   const std::vector<std::uint32_t> end = word_ends(whole);
>   if (!can_split(whole, level) || part >= (std::size_t{1} << (3 * level)) ||
>       (end.empty() && !whole.cells.empty())) {
>     return b;
>   }
>   b.shape = whole.shape;
>   b.shape.grid_level = level;  // the part's own entry, and the octree of the whole below it
>   b.slack = whole.slack;
>   b.set = whole.set;
>   b.tables = whole.tables;
>   b.fine = whole.fine;
>   // Everywhere else a brick without a list: a point there is left to the whole.
>   brick::Cell none{};
>   none.first = brick::kTooLong;
>   none.side = brick::kAllRedo;
>   b.cells.push_back(none);
>   b.grid.assign(std::size_t{1} << (3 * level), brick::kLeafBit);
>   constexpr std::uint32_t kNotYet = 0xFFFFFFFFU;
>   std::vector<std::uint32_t> moved(whole.cells.size(), kNotYet);
>   const auto copy = [&](const auto& self, std::uint32_t entry) -> std::uint32_t {
>     if ((entry & brick::kLeafBit) != 0U) {
>       const std::uint32_t c = entry & ~brick::kLeafBit;
>       if (moved[c] == kNotYet) {
>         brick::Cell cell = whole.cells[c];
>         if (cell.side != brick::kAllRedo) {
>           const auto first = static_cast<std::uint32_t>(b.words.size());
>           b.words.insert(b.words.end(), whole.words.begin() + cell.first,
>                          whole.words.begin() + end[c]);
>           cell.first = first;
>         }
>         moved[c] = static_cast<std::uint32_t>(b.cells.size());
>         b.cells.push_back(cell);
>       }
>       return brick::kLeafBit | moved[c];
>     }
>     const auto at = static_cast<std::uint32_t>(b.nodes.size());
>     b.nodes.resize(b.nodes.size() + 8);
>     for (std::uint32_t i = 0; i < 8; ++i) {
>       const std::uint32_t to = self(self, whole.nodes[entry + i]);
>       b.nodes[at + i] = to;
>     }
>     return at;
>   };
>   // A part is numbered as the grid of its level is laid out.
>   b.grid[part] = copy(copy, entry_of(whole, level, part));
>   return b;
> }
>
> std::vector<Bricks> split_bricks(const Bricks& whole, int level) {
>   std::vector<Bricks> out;
>   if (!can_split(whole, level) || (word_ends(whole).empty() && !whole.cells.empty())) {
>     return out;
>   }
>   for (std::size_t k = 0; k < (std::size_t{1} << (3 * level)); ++k) {
>     out.push_back(part_bricks(whole, level, k));
>   }
>   return out;
> }
>
> std::vector<std::size_t> part_bytes(const Bricks& whole, int level) {
>   std::vector<std::size_t> out;
>   const std::vector<std::uint32_t> end = word_ends(whole);
>   if (!can_split(whole, level) || (end.empty() && !whole.cells.empty())) {
>     return out;
>   }
>   // A brick that more entries reach is counted for each: so this is at most.
>   const auto bytes = [&](const auto& self, std::uint32_t entry) -> std::size_t {
>     if ((entry & brick::kLeafBit) != 0U) {
>       const brick::Cell& cell = whole.cells[entry & ~brick::kLeafBit];
>       const std::size_t words =
>           cell.side == brick::kAllRedo ? 0 : end[entry & ~brick::kLeafBit] - cell.first;
>       return sizeof(brick::Cell) + 4 * words;
>     }
>     std::size_t sum = 4 * 8;
>     for (std::uint32_t i = 0; i < 8; ++i) {
>       sum += self(self, whole.nodes[entry + i]);
>     }
>     return sum;
>   };
>   out.assign(std::size_t{1} << (3 * level),
>              4 * (std::size_t{1} << (3 * level)) + sizeof(brick::Cell));
>   for (std::size_t k = 0; k < out.size(); ++k) {
>     out[k] += bytes(bytes, entry_of(whole, level, k));
>   }
>   return out;
> }
>
> brick::View Bricks::view() const {
>   brick::View v = shape;
>   v.grid = grid.data();
>   v.nodes = nodes.data();
>   v.cells = cells.data();
>   v.words = words.data();
>   v.fine = fine.get();
>   v.patches = tables == nullptr ? brick::Patches{} : patches_of(*tables);
>   return v;
> }
>
> std::size_t Bricks::bytes() const {
>   return 4 * (grid.size() + nodes.size() + words.size()) + sizeof(brick::Cell) * cells.size() +
>          (tables == nullptr ? 0 : sizeof(brick::Piece) * tables->pieces.size());
> }
>
> void evaluate(const Bricks& bricks, std::span<const Vec3> points, std::span<brick::Answer> out,
>               unsigned threads) {
>   const brick::Placed alone = brick::placed(bricks.view());
>   evaluate(std::span(&alone, 1), points, out, threads);
> }
>
> void evaluate(std::span<const brick::Placed> solids, std::span<const Vec3> points,
>               std::span<brick::Answer> out, unsigned threads) {
>   const auto count = static_cast<std::uint32_t>(solids.size());
>   const std::size_t n = std::min(points.size(), out.size());
>   const std::size_t parts = std::max(1U, threads);
>   const auto work = [&](std::size_t part) {
>     for (std::size_t i = n * part / parts; i < n * (part + 1) / parts; ++i) {
>       out[i] = brick::answer_at(solids.data(), count, points[i].x, points[i].y, points[i].z);
>     }
>   };
>   std::vector<std::thread> pool;
>   for (std::size_t part = 1; part < parts; ++part) {
>     pool.emplace_back(work, part);
>   }
>   work(0);
>   for (std::thread& t : pool) {
>     t.join();
>   }
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[Bricksbytes()]] - `contains` [EXTRACTED]
- [[Bricksview()]] - `contains` [EXTRACTED]
- [[Corner_1]] - `contains` [EXTRACTED]
- [[Filler]] - `contains` [EXTRACTED]
- [[Link]] - `contains` [EXTRACTED]
- [[OnThreads]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[atomic_2]] - `imports` [EXTRACTED]
- [[bend()]] - `contains` [EXTRACTED]
- [[brick_tables()]] - `contains` [EXTRACTED]
- [[brick_tree.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[build_bricks()]] - `contains` [EXTRACTED]
- [[can_split()]] - `contains` [EXTRACTED]
- [[chain_of()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[condition_variable_1]] - `imports` [EXTRACTED]
- [[corners_of()]] - `contains` [EXTRACTED]
- [[cusp_side()]] - `contains` [EXTRACTED]
- [[entry_of()]] - `contains` [EXTRACTED]
- [[evaluate()_3]] - `contains` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[flat()]] - `contains` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[grows_at()]] - `contains` [EXTRACTED]
- [[left_of()]] - `contains` [EXTRACTED]
- [[mutex_16]] - `imports` [EXTRACTED]
- [[part_bricks()]] - `contains` [EXTRACTED]
- [[part_bytes()]] - `contains` [EXTRACTED]
- [[part_of()_1]] - `contains` [EXTRACTED]
- [[patch_pieces.h]] - `imports` [EXTRACTED]
- [[patches_of()_1]] - `contains` [EXTRACTED]
- [[plain()]] - `contains` [EXTRACTED]
- [[split_bricks()]] - `contains` [EXTRACTED]
- [[string_122]] - `imports` [EXTRACTED]
- [[thread_4]] - `imports` [EXTRACTED]
- [[unit()]] - `contains` [EXTRACTED]
- [[unordered_map_5]] - `imports` [EXTRACTED]
- [[word_ends()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185