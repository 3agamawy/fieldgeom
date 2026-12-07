---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 104"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# bricks_build.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/bricks_build.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp) · 1,305 lines

Recent commits:

- 2026-12-07 · `e0c3e662` · bricks: one solid as float32 cells with a stated error, on the processor and on the graphics card

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Cutting a solid into bricks. Everything is decided in float64 from the FaceSet's own kernels.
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

> [!abstract]- Full source (1,305 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Cutting a solid into bricks. Everything is decided in float64 from the FaceSet's own kernels.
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
> #include <cstring>
> #include <thread>
>
> #include "face_set_data.h"
> #include "fieldgeom/brep/bricks.h"
>
> namespace fg::brep {
> namespace {
>
> constexpr double kU = 0x1p-24;
> constexpr double kSame = 1e-7;  // points of one corner closer together than this are one point
> // What a point of the reference costs, when one entry of a list costs 1. Measured: the reference
> // takes about 5 us on all threads, an entry about 5 ns.
> constexpr double kReferenceWork = 1000.0;
>
> double distance_error(double H, double D, double radii) {
>   return kU * (70.0 * H + 12.0 * (D + radii));
> }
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
> struct Shared {
>   const FaceSet& set;
>   const FaceSet::Data& d;
>   BrickOptions options;
>   std::vector<std::vector<Corner>> corners;  // by face
>   std::vector<std::vector<Link>> chains;     // by edge
> };
>
> struct FaceRef {
>   std::uint32_t face = 0;
>   bool in = false;  // every foot point of the cell lies inside the face
> };
> // The few different points nearest to a place, out of many that are offered.
> struct Anchors {
>   static constexpr int kMost = 4;
>   Vec3 x[kMost];
>   double far[kMost] = {};
>   int count = 0;
>
>   void offer(double distance, const Vec3& point) {
>     for (int i = 0; i < count; ++i) {
>       if (norm(x[i] - point) < kSame) {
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
>     }
>     x[i] = point;
>     far[i] = distance;
>   }
> };
>
> // The eight corners of a cell and how far each is from a few points of the solid.
> struct Corners {
>   Vec3 at[8];
>   double upper[Anchors::kMost][8] = {};
>   int anchors = 0;
>   double pad = 0.0;
>
>   // The box about c with the half sides a, b and d.
>   void start(const Vec3& c, const Vec3& a, const Vec3& b, const Vec3& d) {
>     for (int k = 0; k < 8; ++k) {
>       at[k] = c + ((k & 1) != 0 ? a : -a) + ((k & 2) != 0 ? b : -b) + ((k & 4) != 0 ? d : -d);
>     }
>   }
>   void start(const Vec3& c, double half) {
>     start(c, {half, 0.0, 0.0}, {0.0, half, 0.0}, {0.0, 0.0, half});
>   }
>   void measure(const Anchors& from, double pad_) {
>     pad = pad_;
>     anchors = from.count;
>     for (int i = 0; i < anchors; ++i) {
>       for (int k = 0; k < 8; ++k) {
>         upper[i][k] = norm(at[k] - from.x[i]);
>       }
>     }
>   }
>   // Is something with these distances at the corners never the nearest in the cell?
>   bool beats(const double (&lower)[8]) const {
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
>   // The same for everything within r of a convex set whose point nearest to c is x.
>   bool beats(const Vec3& c, const Vec3& x, double r = 0.0) const {
>     const Vec3 way = c - x;
>     const double len = norm(way);
>     if (!(len > r + pad)) {
>       return false;
>     }
>     double lower[8];
>     for (int k = 0; k < 8; ++k) {
>       lower[k] = dot(way, at[k] - x) / len - r;
>     }
>     return beats(lower);
>   }
>   // For everything within r of a circle. Seen from outside the circle is the rim of a disc. Seen
>   // from inside, with (a, b) the unit way from c to the circle in the half plane of the axis, its
>   // distance is at least a (R - rho) + b h, which is concave because rho is convex and a > 0.
>   bool beats_ring(const Vec3& c, const Frame3& f, double R, double r) const {
>     const Vec3 l = to_local(f, c);
>     const double rho = std::hypot(l.x, l.y);
>     if (rho >= R) {
>       return beats(c, f.origin + rotate(f, Vec3{l.x * R / rho, l.y * R / rho, 0.0}), r);
>     }
>     const double len = std::hypot(R - rho, l.z);
>     if (!(len > r + pad)) {
>       return false;
>     }
>     double lower[8];
>     for (int k = 0; k < 8; ++k) {
>       const Vec3 p = to_local(f, at[k]);
>       lower[k] = ((R - rho) * (R - std::hypot(p.x, p.y)) + l.z * p.z) / len - r;
>     }
>     return beats(lower);
>   }
>   bool beats(const Vec3& c, const Box3& b) const {
>     return beats(c, Vec3{std::clamp(c.x, b.lo.x, b.hi.x), std::clamp(c.y, b.lo.y, b.hi.y),
>                          std::clamp(c.z, b.lo.z, b.hi.z)});
>   }
>   bool beats(const Vec3& c, const SurfaceGeom& g, const Vec3& foot) const {
>     if (g.kind == SurfaceKind::Plane) {
>       return beats(c, foot);
>     }
>     double lower[8];
>     if (g.kind == SurfaceKind::Torus) {
>       const Vec3 l = to_local(g.frame, c);
>       const double rho = std::hypot(l.x, l.y);
>       if (std::hypot(rho - g.big, l.z) >= g.r) {
>         return beats_ring(c, g.frame, g.big, g.r);
>       }
>       if (!(rho > pad)) {
>         return false;
>       }
>       // Inside the tube: r minus the distance to the circle, which is at most that to x.
>       const Vec3 x =
>           g.frame.origin + rotate(g.frame, Vec3{l.x * g.big / rho, l.y * g.big / rho, 0.0});
>       for (int k = 0; k < 8; ++k) {
>         lower[k] = g.r - norm(at[k] - x);
>       }
>       return beats(lower);
>     }
>     if (g.kind == SurfaceKind::Cone) {
>       const double c1 = 1.0 / std::sqrt(1.0 + g.k * g.k);
>       const double s1 = g.k * c1;
>       const auto off = [&](const Vec3& p) {
>         const Vec3 l = to_local(g.frame, p);
>         return std::hypot(l.x, l.y) * c1 - (l.z + g.r / g.k) * s1;
>       };
>       if (off(c) >= 0.0) {
>         const Vec3 l = to_local(g.frame, c);
>         const bool side = std::hypot(l.x, l.y) * s1 + (l.z + g.r / g.k) * c1 > 0.0;
>         return side && beats(c, foot);  // the solid cone is convex
>       }
>       for (int k = 0; k < 8; ++k) {
>         lower[k] = -off(at[k]);
>       }
>       return beats(lower);
>     }
>     const auto off_axis = [&](const Vec3& p) {
>       const Vec3 l = to_local(g.frame, p);
>       return g.kind == SurfaceKind::Sphere ? norm(l) : std::hypot(l.x, l.y);
>     };
>     if (off_axis(c) >= g.r) {
>       return beats(c, foot);  // the solid ball or cylinder is convex
>     }
>     for (int k = 0; k < 8; ++k) {
>       lower[k] = g.r - off_axis(at[k]);
>     }
>     return beats(lower);
>   }
>   // `at`: the point of the edge nearest to c.
>   bool beats(const Vec3& c, const PEdge& e, const Vec3& nearest) const {
>     if (e.pieces == kNoIndex && e.st.kind == CurveKind::Line) {
>       return beats(c, nearest);
>     }
>     return beats(c, e.box) || (e.pieces == kNoIndex && e.st.kind == CurveKind::Circle &&
>                                beats_ring(c, e.st.frame, e.st.a, 0.0));
>   }
> };
>
> struct Lists {
>   Corners corners;
>   std::vector<FaceRef> faces;
>   std::vector<std::uint32_t> edges;
>   std::vector<std::uint32_t> dark;
>   double upper = kInf;  // the distance from the centre to the solid is at most this
>   std::uint32_t side = brick::kOpen;
> };
>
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
> std::vector<Corner> corners_of(const FaceSet::Data& d, const PFace& f) {
>   std::vector<Corner> out(f.trim.size());
>   struct End {
>     std::uint32_t vertex;
>     std::uint32_t use;
>     int end;
>     Vec3 left;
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
>       ends.push_back({end == 0 ? e.v0 : e.v1, i, end, left_of(f, f.trim[i].along, x, grows)});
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
>       sum = norm(sum) > 1e-2 ? unit(sum) : Vec3{};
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
> constexpr double kStray = 2e-5;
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
>         const double by = f.exact ? 0.6 * L * bend(f.g, k.middle, L) : 0.0;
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
> // How far the foot points of a ball of radius H about c may lie from the foot of c.
> double spread(const SurfaceGeom& g, const Vec3& c, double H) {
>   if (g.kind == SurfaceKind::Plane) {
>     return H;
>   }
>   const Vec3 l = to_local(g.frame, c);
>   const double rho = g.kind == SurfaceKind::Sphere ? norm(l) : std::hypot(l.x, l.y);
>   const double least = rho - H;
>   if (!(least > 1e-9 * (1.0 + g.r + g.big))) {
>     return kInf;
>   }
>   switch (g.kind) {
>     case SurfaceKind::Cone: {
>       const double c1 = 1.0 / std::sqrt(1.0 + g.k * g.k);
>       const double across = std::fabs(rho - g.r - g.k * l.z) * c1;
>       return H * (1.0 + (rho + across + 2.0 * H) / least);
>     }
>     case SurfaceKind::Torus: {
>       const double t = std::hypot(rho - g.big, l.z) - H;
>       return t > 1e-9 * g.r ? H * (g.r / t + (g.big + g.r) / least) : kInf;
>     }
>     default:
>       return H * std::max(1.0, g.r / least);
>   }
> }
>
> class Encoder {
>  public:
>   explicit Encoder(const Shared& s) : s_(s), d_(s.d) {}
>
>   std::vector<float> words;
>   std::uint32_t count = 0;
>   std::uint32_t cost = 0;
>   double error = 0.0;
>
>   // Writes the list of a cell. False: it cannot be written, or takes too much work.
>   bool write(const Vec3& c, double H, const Lists& lists, double reach) {
>     words.clear();
>     ends_.clear();
>     count = cost = 0;
>     c_ = c;
>     D_ = reach;
>     error = distance_error(H, D_, 0.0);
>     for (const FaceRef& ref : lists.faces) {
>       if (!face(ref, lists, H)) {
>         return false;
>       }
>     }
>     for (const std::uint32_t index : lists.edges) {
>       edge_entry(index, lists, H);
>     }
>     for (const End& end : ends_) {
>       if (!end.beaten && !lists.corners.beats(c_, end.x)) {
>         head(brick::kPoint, 0, 0, end.face);
>         put(end.x - c_);
>         put(end.normal);
>         cost += 1;
>       }
>     }
>     for (const std::uint32_t index : lists.dark) {
>       box(brick::kDark, d_.faces[index].box, d_.faces[index].model_face);
>     }
>     error *= 1.0 + 1e-3;
>     return true;
>   }
>
>  private:
>   struct End {
>     std::uint32_t vertex;
>     std::uint32_t face;
>     Vec3 x;
>     Vec3 normal;
>     bool beaten;
>   };
>
>   void put(double v) { words.push_back(static_cast<float>(v)); }
>   void put(const Vec3& v) {
>     put(v.x);
>     put(v.y);
>     put(v.z);
>   }
>   void put_word(std::uint32_t w) {
>     float f;
>     std::memcpy(&f, &w, 4);
>     words.push_back(f);
>   }
>   void head(std::uint32_t kind, std::uint32_t flags, std::uint32_t votes, std::uint32_t face) {
>     put_word(kind | flags << 4 | votes << 16);
>     put_word(face);
>     ++count;
>   }
>   void numbers_of_box(const Box3& b, const Vec3& from) {
>     put(b.lo - from);
>     put(b.hi - from);
>   }
>
>   // Can no point that `corners` stands for have the link as its nearest, or as near as `limit`?
>   static bool out_of_reach(const Link& k, const Corners& corners, const Vec3& c, double limit) {
>     if (box_distance(k.arc.box, c) > limit + kStray) {
>       return true;
>     }
>     if (!(k.arc.off < kInf)) {
>       return corners.beats(c, k.arc.box);
>     }
>     const Vec3 chord = k.arc.to - k.arc.from;
>     const double s = std::clamp(dot(c - k.arc.from, chord) / dot(chord, chord), 0.0, 1.0);
>     return corners.beats(c, k.arc.from + s * chord, k.fat);
>   }
>
>   // One link relative to `from`, for points within X of it. `normal`: at its middle.
>   void link(const Link& k, const Vec3& from, double X, bool vote, std::uint32_t face,
>             const Vec3& normal, double& radii) {
>     const std::uint32_t past = brick::kLoose | (k.past_start ? brick::kPastStart : 0U) |
>                                (k.past_end ? brick::kPastEnd : 0U);
>     const auto start = [&](std::uint32_t kind, std::uint32_t flags) {
>       if (vote) {
>         put_word(kind | flags << 4);
>       } else {
>         head(kind, flags, 0, face);
>       }
>     };
>     const Vec3 chord = k.arc.to - k.arc.from;
>     if (!(k.arc.radius > 0.0)) {
>       const double len = norm(chord);
>       const Vec3 u = chord / len;
>       const double t = dot(from - k.arc.from, u);
>       start(brick::kLine, past);
>       put(k.arc.from + t * u - from);
>       put(u);
>       put(-t);
>       put(len - t);
>       put(normal);
>       return;
>     }
>     const Vec3 r0 = unit(k.arc.from - k.arc.centre);
>     const Vec3 r1 = unit(k.arc.to - k.arc.centre);
>     const Frame3 f{k.arc.centre, r0, cross(k.arc.axis, r0), k.arc.axis};
>     const bool direct = norm(Vec3{to_local(f, from).x, to_local(f, from).y, 0.0}) < 4.0 * X;
>     start(brick::kCircle, past | brick::kArcMinor | (direct ? brick::kDirect : 0U));
>     axis(f, k.arc.radius, from, X, true, radii);
>     put(to_local(f, from).z);
>     put(dot(normal, unit(k.middle - k.arc.centre)));
>     put(dot(normal, k.arc.axis));
>     put(cross(k.arc.axis, r0));
>     put(k.arc.from - from);
>     put(cross(r1, k.arc.axis));
>     put(k.arc.to - from);
>   }
>   void box(std::uint32_t kind, const Box3& b, std::uint32_t face) {
>     head(kind, 0, 0, face);
>     numbers_of_box(b, c_);
>     cost += 1;
>   }
>
>   // a z R c: an axis as radial() reads it. X: how far from `from` points are asked about.
>   std::uint32_t axis(const Frame3& f, double r, const Vec3& from, double X, bool with_z,
>                      double& radii) {
>     Vec3 l = to_local(f, from);
>     if (with_z) {
>       l.z = 0.0;
>     }
>     const double rho = norm(l);
>     put(rotate(f, l));
>     if (with_z) {
>       put(f.z);
>     }
>     put(r);
>     put(rho - r);
>     const bool direct = rho < 4.0 * X;
>     if (direct) {
>       radii = std::max(radii, r);
>     }
>     return direct ? brick::kDirect : 0U;
>   }
>
>   // The part of a line or circle edge between its ends, for points within X of `from`. `across`
>   // is the stored normal at a point of the edge. Returns false when no such point has its nearest
>   // point of the curve on the edge. `votes`: no face word, and not counted.
>   template <class Across>
>   bool curve(const PEdge& e, const Vec3& from, double X, bool vote, std::uint32_t face,
>              const Across& across, bool& whole, double& radii) {
>     const Stretch& st = e.st;
>     const Vec3 l = to_local(st.frame, from);
>     const auto start = [&](std::uint32_t kind, std::uint32_t flags) {
>       if (vote) {
>         put_word(kind | flags << 4);
>       } else {
>         head(kind, flags, 0, face);
>       }
>     };
>     if (st.kind == CurveKind::Line) {
>       const double t0 = st.t0 - l.x;
>       const double t1 = st.t1 - l.x;
>       if (t0 > X || t1 < -X) {
>         return false;
>       }
>       whole = t0 < -X && t1 > X;
>       start(brick::kLine, 0);
>       put((-l.y) * st.frame.y + (-l.z) * st.frame.z);
>       put(st.frame.x);
>       put(t0);
>       put(t1);
>       put(across(st.frame.origin + (0.5 * (st.t0 + st.t1)) * st.frame.x));
>       return true;
>     }
>     const Tri on = std::isfinite(X)
>                        ? on_stretch(st, Interval(l.x - X, l.x + X), Interval(l.y - X, l.y + X))
>                        : (st.sweep == Sweep::Full ? Tri::Yes : Tri::Maybe);
>     if (on == Tri::No) {
>       return false;
>     }
>     whole = on == Tri::Yes;
>     std::uint32_t flags = 0;
>     if (!whole) {
>       flags = st.sweep == Sweep::Minor  ? brick::kArcMinor
>               : st.sweep == Sweep::Half ? brick::kArcHalf
>                                         : brick::kArcMajor;
>     }
>     const std::size_t at = words.size();
>     start(brick::kCircle, flags);
>     flags |= axis(st.frame, st.a, from, X, true, radii);
>     const std::uint32_t full = brick::kCircle | flags << 4;
>     std::memcpy(&words[at], &full, 4);
>     put(l.z);
>     // A circle on one of the five surfaces is a place where the surface keeps its angle to the
>     // circle's axis. Where it does not, the two ends of the stretch tell different things.
>     const auto turned = [&](const Dir2& t) {
>       const double len = std::hypot(t.c, t.s);
>       const Vec3 r = (t.c / len) * st.frame.x + (t.s / len) * st.frame.y;
>       const Vec3 n = across(st.frame.origin + st.a * r);
>       return Vec3{dot(n, r), dot(n, st.frame.z), norm(n)};
>     };
>     const Vec3 one = turned(st.d0);
>     const Vec3 two = turned({-st.d0.s, st.d0.c});
>     const bool steady =
>         norm(one - two) < 1e-5 && std::fabs(std::hypot(one.x, one.y) - one.z) < 1e-5;
>     put(steady ? one.x : 0.0);
>     put(steady ? one.y : 0.0);
>     if (!whole) {
>       const auto way = [&](const Dir2& t) { return unit(t.c * st.frame.x + t.s * st.frame.y); };
>       put(cross(st.frame.z, way(st.d0)));
>       put(st.frame.origin + st.a * way(st.d0) - from);
>       put(cross(way(st.d1), st.frame.z));
>       put(st.frame.origin + st.a * way(st.d1) - from);
>     }
>     return true;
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
>   void edge_entry(std::uint32_t index, const Lists& lists, double H) {
>     const PEdge& e = d_.edges[index];
>     const std::uint32_t face = d_.faces[e.face[0]].model_face;
>     const auto across = [&](const Vec3& x) {
>       if (e.uses != 2 || e.seam) {
>         return Vec3{};
>       }
>       const PFace& a = d_.faces[e.face[0]];
>       const PFace& b = d_.faces[e.face[1]];
>       IVec3 na;
>       IVec3 nb;
>       if (!a.exact || !b.exact || !normal_at(a.g, IVec3(x), na) || !normal_at(b.g, IVec3(x), nb)) {
>         return Vec3{};
>       }
>       return (d_.flip * a.sense) * na.mid() + (d_.flip * b.sense) * nb.mid();
>     };
>     bool whole = false;
>     double radii = 0.0;
>     const bool is_plain = plain(e);
>     if (!is_plain) {
>       for (const Link& k : s_.chains[index]) {
>         if (out_of_reach(k, lists.corners, c_, D_)) {
>           continue;
>         }
>         if (!(k.arc.off < kInf)) {
>           box(brick::kRedo, k.arc.box, face);
>           continue;
>         }
>         // Without a normal: where a link is the nearest thing, it does not tell the side. The
>         // nearest point of the chain is not the nearest point of the edge, and how far the two
>         // may be apart is not bounded here.
>         link(k, c_, H, false, face, Vec3{}, radii);
>         error = std::max(error, distance_error(H, D_, radii) + k.arc.off);
>         cost += k.arc.radius > 0.0 ? 2 : 1;
>       }
>     } else if (curve(e, c_, H, false, face, across, whole, radii)) {
>       error = std::max(error, distance_error(H, D_, radii));
>       cost += e.st.kind == CurveKind::Line ? 1 : 2;
>     }
>     if (!has_ends(e)) {
>       return;
>     }
>     for (const int end : {0, 1}) {
>       const Vec3 x = end_point(e, end);
>       const std::uint32_t v = end == 0 ? e.v0 : e.v1;
>       // Is the nearest point of this edge always on the near side of the end?
>       const bool beaten =
>           is_plain && (whole || (e.st.kind == CurveKind::Line && dot(c_ - x, st_way(e, end)) > H));
>       bool known = false;
>       for (End& other : ends_) {
>         if (other.vertex == v && norm(other.x - x) < kSame) {
>           other.beaten = other.beaten || beaten;
>           known = true;
>         }
>       }
>       if (!known) {
>         const PVertex& pv = d_.vertices[v];
>         const Vec3 n = pv.decided ? d_.flip * unit(pv.normal.mid()) : Vec3{};
>         const bool far = norm(c_ - x) > D_;
>         ends_.push_back({v, face, x, n, beaten || far});
>       }
>     }
>   }
>   // From an end of a line edge along the edge.
>   static Vec3 st_way(const PEdge& e, int end) { return end == 0 ? e.st.frame.x : -e.st.frame.x; }
>
>   bool face(const FaceRef& ref, const Lists& lists, double H) {
>     const PFace& f = d_.faces[ref.face];
>     const SurfaceGeom& g = f.g;
>     const double sense = d_.flip * f.sense;
>     const std::size_t at = words.size();
>     const Vec3 l = to_local(g.frame, c_);
>     double radii = 0.0;
>     std::uint32_t kind = brick::kPlane;
>     std::uint32_t flags = 0;
>     head(0, 0, 0, f.model_face);
>     put_word(0);
>     switch (g.kind) {
>       case SurfaceKind::Plane:
>         put(sense * g.frame.z);
>         put(sense * l.z);
>         break;
>       case SurfaceKind::Cylinder:
>         kind = brick::kCylinder;
>         flags = axis(g.frame, g.r, c_, H, true, radii);
>         put(sense);
>         break;
>       case SurfaceKind::Sphere:
>         kind = brick::kSphere;
>         flags = axis(g.frame, g.r, c_, H, false, radii);
>         put(sense);
>         break;
>       case SurfaceKind::Cone: {
>         kind = brick::kCone;
>         const double rho = std::hypot(l.x, l.y);
>         const double c1 = 1.0 / std::sqrt(1.0 + g.k * g.k);
>         const double s1 = g.k * c1;
>         const double up = l.z + g.r / g.k;
>         const double along = rho * s1 + up * c1;
>         flags = axis(g.frame, rho, c_, H, true, radii);
>         put(sense);
>         put(rho * c1 - up * s1);
>         put(along);
>         put(c1);
>         put(s1);
>         if (along <= H * (1.0 + 1e-6)) {
>           apex(f, sense);
>         }
>         break;
>       }
>       default:
>         kind = brick::kTorus;
>         flags = axis(g.frame, g.big, c_, H, true, radii);
>         put(sense);
>         put(l.z);
>         put(g.r);
>         radii += g.r;
>         break;
>     }
>     error = std::max(error, distance_error(H, D_, radii));
>     cost += kind == brick::kPlane ? 1 : 2;
>     std::uint32_t votes = 0;
>     if (!ref.in && !f.trim.empty()) {
>       const std::size_t from = words.size();
>       if (!boundary(f, s_.corners[ref.face], lists, H, radii, votes)) {
>         return false;
>       }
>       const auto length = static_cast<std::uint32_t>(words.size() - from);
>       std::memcpy(&words[at + 2], &length, 4);
>       cost += (votes + 1) / 2;
>     }
>     const std::uint32_t full = kind | flags << 4 | votes << 16;
>     std::memcpy(&words[at], &full, 4);
>     return true;
>   }
>
>   // The tip of a cone, when it is a point of the face.
>   void apex(const PFace& f, double sense) {
>     const Vec3 tip = f.g.frame.origin - (f.g.r / f.g.k) * f.g.frame.z;
>     const Tri in = in_trim(d_, f, IVec3(tip));
>     if (in != Tri::No) {
>       const Vec3 n = in == Tri::Yes ? (-sense) * f.g.frame.z : Vec3{};
>       ends_.push_back({kNoIndex, f.model_face, tip, n, norm(c_ - tip) > D_});
>     }
>   }
>
>   // A box around the foot points of the cell. X: none is farther than this from q, the foot of the
>   // centre.
>   Corners feet_of(const SurfaceGeom& g, const Lists& lists, const Vec3& q, double H, double X,
>                   const Anchors& anchors) const {
>     Corners o;
>     const Vec3 l = to_local(g.frame, q);
>     const double rho = std::hypot(l.x, l.y);
>     if (g.kind == SurfaceKind::Plane) {
>       for (int k = 0; k < 8; ++k) {  // the feet of the cell's corners
>         const Vec3& p = lists.corners.at[k];
>         o.at[k] = p - to_local(g.frame, p).z * g.frame.z;
>       }
>     } else if (g.kind == SurfaceKind::Cylinder && X < g.r && rho > 0.0) {
>       // Along the axis the feet are as far apart as the points. Around it a chord of length X
>       // leaves the tangent plane by X^2 / 2r.
>       const Vec3 u = rotate(g.frame, Vec3{l.x / rho, l.y / rho, 0.0});
>       o.start(q, H * (1.0 + 1e-9) * g.frame.z, X * cross(g.frame.z, u), (0.5 * X * X / g.r) * u);
>     } else {
>       o.start(q, X);
>     }
>     o.measure(anchors, 10.0 * (1e-9 * (1.0 + d_.reach) + kSame));
>     return o;
>   }
>
>   // The pieces of a face's boundary that can be nearest to a foot point of the cell.
>   bool boundary(const PFace& f, const std::vector<Corner>& corners, const Lists& lists, double H,
>                 double face_radii, std::uint32_t& votes) {
>     const Vec3 q = foot(f.g, c_).point.mid();
>     const double wide = spread(f.g, c_, H);
>     double nearest = kInf;
>     Anchors anchors;
>     for_edges(
>         d_.edges, f, [&](const Box3& b) { return box_distance(b, q) > nearest; },
>         [&](std::uint32_t i) {
>           const Nearest n = nearest_on(d_, d_.edges[f.trim[i].edge], q);
>           nearest = std::min(nearest, n.distance.hi());
>           anchors.offer(n.distance.hi(), n.point.mid());
>           return true;
>         });
>     const double all = 2.0 * (f.g.r + f.g.big) + norm(f.box.hi - f.box.lo) + nearest;
>     const double X = std::min(wide * (1.0 + 1e-9) + 1e-9 * (1.0 + d_.reach), all);
>     const double limit = nearest + 2.0 * X;
>     const Corners feet = feet_of(f.g, lists, q, H, X, anchors);
>     // The error of a foot point, and of the votes on it.
>     const double rho = norm(to_local(f.g.frame, c_));
>     const double across = kU * (40.0 * H + 8.0 * rho);
>     const std::size_t tau = words.size();
>     put(0.0);
>     put(f.g.kind == SurfaceKind::Plane ? 0.0 : 4.0 * across);
>     put(q - c_);
>     double radii = 0.0;
>     double stray = 0.0;
>     std::vector<std::pair<std::uint32_t, Vec3>> seen;
>     const bool ok = for_edges(
>         d_.edges, f, [&](const Box3& b) { return box_distance(b, q) > limit; },
>         [&](std::uint32_t i) {
>           const TrimUse& use = f.trim[i];
>           const PEdge& e = d_.edges[use.edge];
>           const Nearest n = nearest_on(d_, e, q);
>           if (n.distance.lo() > limit || feet.beats(q, e, n.point.mid())) {
>             return true;
>           }
>           if (votes > 1000) {
>             return false;
>           }
>           bool whole = false;
>           const auto across_at = [&](const Vec3& x) {
>             return left_of(f, use.along, x, grows_at(e.st, x));
>           };
>           if (!plain(e)) {
>             for (const Link& k : s_.chains[use.edge]) {
>               if (out_of_reach(k, feet, q, limit)) {
>                 continue;
>               }
>               ++votes;
>               // What the nearest point x' of a link says is what a point x of the edge says that
>               // lies within `off` of x' on the same part of the edge: the two ways into the face
>               // are within kTurn of each other, and the two points within `off`, which tauA
>               // holds. And x is at most 2 off farther from the foot than the nearest point of the
>               // whole boundary, so both tell the same side unless two pieces of the boundary pass
>               // that close to each other, and then the votes disagree and the point is redone.
>               if (k.arc.off < kInf) {
>                 link(k, q, X, true, 0, left_of(f, use.along, k.middle, k.way), radii);
>                 stray = std::max(stray, k.arc.off);
>               } else {
>                 put_word(brick::kRedo);
>                 numbers_of_box(k.arc.box, q);
>               }
>             }
>           } else if (curve(e, q, X, true, 0, across_at, whole, radii)) {
>             ++votes;
>           }
>           if (has_ends(e) && !whole) {
>             for (const int end : {0, 1}) {
>               const Vec3 x = end_point(e, end);
>               const std::uint32_t v = end == 0 ? e.v0 : e.v1;
>               const bool known = std::any_of(seen.begin(), seen.end(), [&](const auto& other) {
>                 return other.first == v && norm(other.second - x) < kSame;
>               });
>               if (known || norm(x - q) > limit || feet.beats(q, x)) {
>                 continue;
>               }
>               seen.emplace_back(v, x);
>               put_word(brick::kPoint);
>               put(x - q);
>               put(corners[i].left[end]);
>               ++votes;
>             }
>           }
>           return true;
>         });
>     const double foot_error = kU * (70.0 * H + 40.0 * (D_ + face_radii));
>     const double vote_error = kU * (70.0 * X + 30.0 * (limit + radii));
>     words[tau] = static_cast<float>(2.0 * (foot_error + vote_error) + 6.0 * stray + 2.0 * kSame);
>     error = std::max(error, distance_error(H, D_, face_radii) + stray);
>     return ok;
>   }
>
>   const Shared& s_;
>   const FaceSet::Data& d_;
>   Vec3 c_;
>   double D_ = 0.0;
>   std::vector<End> ends_;
> };
>
> // Builds one part of the octree into arrays of its own.
> class Task {
>  public:
>   explicit Task(const Shared& s) : s_(s), d_(s.d), encoder_(s) {}
>
>   std::vector<std::uint32_t> nodes;
>   std::vector<brick::Cell> cells;
>   std::vector<float> words;
>   std::uint32_t most_cells = 0;
>
>   static double corner(double half, double reach) {
>     return half * 1.7320508075688772 * (1.0 + 1e-9) + 1e-12 * (1.0 + reach);
>   }
>
>   // What of `from` can be nearest to a point of the cell. `moved`: how far the centre is from
>   // the centre `from` was made for.
>   void narrow(const Vec3& c, double half, double moved, const Lists& from, Lists& to) {
>     const double H = corner(half, d_.reach);
>     double U = from.upper + moved;
>     to.faces.clear();
>     to.edges.clear();
>     to.dark.clear();
>     to.side = from.side;
>     edges_.clear();
>     faces_.clear();
>     for (const std::uint32_t index : from.edges) {
>       if (box_distance(d_.edges[index].box, c) > U + 2.0 * H) {
>         continue;
>       }
>       const Nearest n = nearest_on(d_, d_.edges[index], c);
>       U = std::min(U, n.distance.hi());
>       edges_.push_back({n.distance.lo(), index, n.point.mid()});
>       anchors_.offer(n.distance.hi(), n.point.mid());
>     }
>     for (const FaceRef& ref : from.faces) {
>       const PFace& f = d_.faces[ref.face];
>       Seen seen;
>       seen.ref = ref;
>       seen.foot = foot(f.g, c);
>       seen.lower = std::max(seen.foot.distance.lo(), box_distance(f.box, c));
>       if (seen.lower > U + 2.0 * H) {
>         continue;
>       }
>       seen.in = ref.in ? Tri::Yes : in_trim(d_, f, seen.foot.point);
>       if (seen.in == Tri::Yes) {
>         U = std::min(U, seen.foot.distance.hi());
>         anchors_.offer(seen.foot.distance.hi(), seen.foot.point.mid());
>       }
>       faces_.push_back(seen);
>     }
>     const double pad = 1e-9 * (1.0 + d_.reach);
>     const double T = U + 2.0 * H + pad;
>     to.upper = U;
>     // The margin covers the rounding of both sides, and how far apart the points of one corner are.
>     to.corners.start(c, half * (1.0 + 1e-9));
>     to.corners.measure(anchors_, 10.0 * (pad + kSame));
>     anchors_.count = 0;
>     double lowest = kInf;
>     for (Seen& seen : faces_) {
>       if (seen.lower > T) {
>         continue;
>       }
>       const PFace& f = d_.faces[seen.ref.face];
>       lowest = std::min(lowest, seen.lower);
>       if (to.corners.beats(c, f.box) || to.corners.beats(c, f.g, seen.foot.point.mid())) {
>         continue;
>       }
>       if (!seen.ref.in) {
>         const double clear = spread(f.g, c, H) + 2.0 * d_.info.tolerance + pad;
>         if (f.trim.empty()) {
>           seen.ref.in = true;
>         } else if (clear < kInf && seen.in != Tri::Maybe) {
>           const Vec3 q = seen.foot.point.mid();
>           const bool same = for_edges(
>               d_.edges, f, [&](const Box3& b) { return box_distance(b, q) > clear; },
>               [&](std::uint32_t i) {
>                 return nearest_on(d_, d_.edges[f.trim[i].edge], q).distance.lo() > clear;
>               });
>           if (same && seen.in == Tri::No) {
>             continue;
>           }
>           seen.ref.in = same;
>         }
>       }
>       to.faces.push_back(seen.ref);
>       order_.push_back({seen.lower, seen.ref});
>     }
>     std::stable_sort(order_.begin(), order_.end(),
>                      [](const Ordered& a, const Ordered& b) { return a.lower < b.lower; });
>     for (std::size_t i = 0; i < order_.size(); ++i) {
>       to.faces[i] = order_[i].ref;
>     }
>     order_.clear();
>     for (const Kept& kept : edges_) {
>       const PEdge& e = d_.edges[kept.index];
>       if (kept.lower > T) {
>         continue;
>       }
>       lowest = std::min(lowest, kept.lower);
>       if (to.corners.beats(c, e, kept.at)) {
>         continue;
>       }
>       to.edges.push_back(kept.index);
>     }
>     for (const std::uint32_t index : from.dark) {
>       if (box_distance(d_.faces[index].box, c) <= T + d_.slack + 0.01) {
>         to.dark.push_back(index);
>       }
>     }
>     // No surface in the cell: one side for all of it.
>     if (to.side == brick::kOpen && to.dark.empty() && lowest > H + d_.slack + pad) {
>       const FaceSetSample s = s_.set.eval(c);
>       if (s.lower_ok && s.upper_ok && s.sign_by != SignBy::None && !s.value.contains(0.0)) {
>         to.side = s.value.lo() > 0.0 ? brick::kOutside : brick::kInside;
>       }
>     }
>   }
>
>   // Returns the octree entry of the cell: a cell, or eight more entries.
>   std::uint32_t visit(const Vec3& c, double half, int level, const Lists& lists) {
>     const double H = corner(half, d_.reach);
>     const double reach = lists.upper + 2.0 * H + 1e-9 * (1.0 + d_.reach);
>     // Far from the solid the error comes from the distance itself, and splitting does not help.
>     const bool too_far = distance_error(0.0, lists.upper - 2.0 * H, 0.0) > s_.options.most_error;
>     const bool may_split = level < s_.options.deepest && cells.size() < most_cells && !too_far;
>     // Splitting makes eight cells out of one, and is worth that only where enough points fall into
>     // the cell and have enough work there. The shares of one level add up to its mean work, so no
>     // level splits more than (mean work) / worth cells.
>     const double share = std::ldexp(1.0, -3 * level);
>     const auto split = [&](double work) {
>       return may_split && work > s_.options.entries && work * share > s_.options.worth;
>     };
>     const std::size_t size = lists.faces.size() + lists.edges.size();
>     if (size <= 96 || !split(static_cast<double>(size))) {
>       const bool written = size < 4000 && encoder_.write(c, H, lists, reach);
>       const bool good = written && encoder_.error <= s_.options.most_error;
>       if (!split(good ? encoder_.cost : kReferenceWork)) {
>         brick::Cell cell{};
>         cell.x = c.x;
>         cell.y = c.y;
>         cell.z = c.z;
>         cell.side = good ? lists.side : brick::kAllRedo;
>         if (cell.side == brick::kAllRedo) {
>           cell.first = !written ? brick::kTooLong : brick::kTooCoarse;
>           cell.count = static_cast<std::uint32_t>(level);
>         } else {
>           cell.first = static_cast<std::uint32_t>(words.size());
>           cell.count = encoder_.count;
>           cell.error = std::nextafter(static_cast<float>(encoder_.error), 1.0F);
>           words.insert(words.end(), encoder_.words.begin(), encoder_.words.end());
>         }
>         cells.push_back(cell);
>         return brick::kLeafBit | static_cast<std::uint32_t>(cells.size() - 1);
>       }
>     }
>     const auto at = static_cast<std::uint32_t>(nodes.size());
>     nodes.resize(nodes.size() + 8);
>     const double quarter = 0.5 * half;
>     for (std::uint32_t i = 0; i < 8; ++i) {
>       const Vec3 to = child(c, quarter, i);
>       Lists mine;
>       narrow(to, quarter, norm(to - c), lists, mine);
>       const std::uint32_t entry = visit(to, quarter, level + 1, mine);
>       nodes[at + i] = entry;
>     }
>     return at;
>   }
>
>   static Vec3 child(const Vec3& c, double quarter, std::uint32_t i) {
>     return {c.x + ((i & 1U) != 0 ? quarter : -quarter), c.y + ((i & 2U) != 0 ? quarter : -quarter),
>             c.z + ((i & 4U) != 0 ? quarter : -quarter)};
>   }
>
>  private:
>   struct Seen {
>     FaceRef ref;
>     Foot foot;
>     double lower = 0.0;
>     Tri in = Tri::Maybe;
>   };
>   struct Kept {
>     double lower;
>     std::uint32_t index;
>     Vec3 at;  // its point nearest to the centre
>   };
>   struct Ordered {
>     double lower;
>     FaceRef ref;
>   };
>   const Shared& s_;
>   const FaceSet::Data& d_;
>   Encoder encoder_;
>   Anchors anchors_;  // the points of the solid nearest to the centre
>   std::vector<Seen> faces_;
>   std::vector<Kept> edges_;
>   std::vector<Ordered> order_;
> };
>
> }  // namespace
>
> std::shared_ptr<const Bricks> build_bricks(std::shared_ptr<const FaceSet> set,
>                                            const BrickOptions& options) {
>   const FaceSet::Data& d = set->data();
>   if (!d.info.closed || d.info.unbounded != 0 || d.exact.empty() || !d.info.bounds.is_finite()) {
>     return nullptr;
>   }
>   Shared shared{*set, d, options, {}, {}};
>   shared.options.deepest = std::clamp(options.deepest, 2, brick::kLevels);
>   shared.chains.resize(d.edges.size());
>   for (std::size_t i = 0; i < d.edges.size(); ++i) {
>     if (!plain(d.edges[i])) {
>       shared.chains[i] = chain_of(d, d.edges[i]);
>     }
>   }
>   shared.corners.resize(d.faces.size());
>   for (const std::uint32_t index : d.exact) {
>     shared.corners[index] = corners_of(d, d.faces[index]);
>   }
>
>   auto out = std::make_shared<Bricks>();
>   out->set = set;
>   out->allow = options.allow;
>   out->slack = d.slack;
>   const Vec3 size = d.info.bounds.hi - d.info.bounds.lo;
>   out->side = std::max({size.x, size.y, size.z}) * (1.0 + 2.0 * options.margin);
>   const Vec3 centre = 0.5 * (d.info.bounds.lo + d.info.bounds.hi);
>   const double half = 0.5 * out->side;
>   out->low = centre - Vec3{half, half, half};
>
>   // The first two levels one after the other, then one task for each of the 64 cells below.
>   Lists all;
>   for (const std::uint32_t index : d.exact) {
>     all.faces.push_back({index, false});
>   }
>   std::vector<char> used(d.edges.size(), 0);
>   for (const std::uint32_t index : d.exact) {
>     for (const TrimUse& use : d.faces[index].trim) {
>       used[use.edge] = 1;
>     }
>   }
>   for (std::uint32_t i = 0; i < d.edges.size(); ++i) {
>     if (used[i] != 0) {
>       all.edges.push_back(i);
>     }
>   }
>   all.dark = d.boxes;
>   std::vector<std::unique_ptr<Task>> tasks;
>   std::vector<std::uint32_t> entry(64);
>   for (int i = 0; i < 64; ++i) {
>     tasks.push_back(nullptr);
>   }
>   std::atomic<int> next{0};
>   const auto work = [&] {
>     for (int i = next++; i < 64; i = next++) {
>       auto task = std::make_unique<Task>(shared);
>       task->most_cells = options.cells / 16;
>       Lists lists[3];
>       lists[0] = all;
>       Vec3 c = centre;
>       double h = half;
>       for (int level = 1; level <= 2; ++level) {
>         const Vec3 to =
>             Task::child(c, 0.5 * h, static_cast<std::uint32_t>(level == 1 ? i / 8 : i % 8));
>         h *= 0.5;
>         task->narrow(to, h, level == 1 ? kInf : norm(to - c), lists[level - 1], lists[level]);
>         c = to;
>       }
>       entry[static_cast<std::size_t>(i)] = task->visit(c, h, 2, lists[2]);
>       tasks[static_cast<std::size_t>(i)] = std::move(task);
>     }
>   };
>   std::vector<std::thread> pool;
>   for (unsigned i = 1; i < std::max(1U, options.threads); ++i) {
>     pool.emplace_back(work);
>   }
>   work();
>   for (std::thread& t : pool) {
>     t.join();
>   }
>
>   // Put together in the order of the tasks, so the result does not depend on the threads.
>   out->nodes.resize(72);
>   for (std::uint32_t i = 0; i < 64; ++i) {
>     Task& t = *tasks[i];
>     const auto nodes = static_cast<std::uint32_t>(out->nodes.size());
>     const auto cells = static_cast<std::uint32_t>(out->cells.size());
>     const auto words = static_cast<std::uint32_t>(out->words.size());
>     const auto moved = [&](std::uint32_t e) {
>       return (e & brick::kLeafBit) != 0 ? e + cells : e + nodes;
>     };
>     for (const std::uint32_t e : t.nodes) {
>       out->nodes.push_back(moved(e));
>     }
>     for (brick::Cell cell : t.cells) {
>       cell.first += cell.side == brick::kAllRedo ? 0 : words;
>       out->cells.push_back(cell);
>     }
>     out->words.insert(out->words.end(), t.words.begin(), t.words.end());
>     out->nodes[8 + i] = moved(entry[i]);
>     tasks[i].reset();
>   }
>   for (std::uint32_t i = 0; i < 8; ++i) {
>     out->nodes[i] = 8 + 8 * i;
>   }
>   // The level that is laid out flat.
>   out->grid_level = std::min(6, shared.options.deepest);
>   const std::uint32_t n = 1U << out->grid_level;
>   out->grid.resize(static_cast<std::size_t>(n) * n * n);
>   for (std::uint32_t z = 0; z < n; ++z) {
>     for (std::uint32_t y = 0; y < n; ++y) {
>       for (std::uint32_t x = 0; x < n; ++x) {
>         std::uint32_t at = 0;
>         for (int shift = out->grid_level - 1; shift >= 0 && (at & brick::kLeafBit) == 0; --shift) {
>           at = out->nodes[at + (((z >> shift) & 1U) << 2 | ((y >> shift) & 1U) << 1 |
>                                 ((x >> shift) & 1U))];
>         }
>         out->grid[(static_cast<std::size_t>(z) * n + y) * n + x] = at;
>       }
>     }
>   }
>   return out;
> }
>
> brick::View Bricks::view() const {
>   brick::View v{};
>   v.grid = grid.data();
>   v.nodes = nodes.data();
>   v.cells = cells.data();
>   v.words = words.data();
>   v.x = low.x;
>   v.y = low.y;
>   v.z = low.z;
>   v.scale = static_cast<double>(1U << brick::kLevels) / side;
>   v.grid_level = grid_level;
>   v.allow = static_cast<float>(allow);
>   v.slack = static_cast<float>(slack);
>   return v;
> }
>
> std::size_t Bricks::bytes() const {
>   return 4 * (grid.size() + nodes.size() + words.size()) + sizeof(brick::Cell) * cells.size();
> }
>
> void evaluate(const Bricks& bricks, std::span<const Vec3> points, std::span<brick::Answer> out,
>               unsigned threads) {
>   const brick::View view = bricks.view();
>   const std::size_t n = std::min(points.size(), out.size());
>   const std::size_t parts = std::max(1U, threads);
>   const auto work = [&](std::size_t part) {
>     for (std::size_t i = n * part / parts; i < n * (part + 1) / parts; ++i) {
>       out[i] = brick::lookup(view, points[i].x, points[i].y, points[i].z);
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
- [[Anchors]] - `contains` [EXTRACTED]
- [[Bricksbytes()]] - `contains` [EXTRACTED]
- [[Bricksview()]] - `contains` [EXTRACTED]
- [[Corner]] - `contains` [EXTRACTED]
- [[Corners]] - `contains` [EXTRACTED]
- [[Encoder]] - `contains` [EXTRACTED]
- [[FaceRef_1]] - `contains` [EXTRACTED]
- [[Link]] - `contains` [EXTRACTED]
- [[Lists]] - `contains` [EXTRACTED]
- [[Shared]] - `contains` [EXTRACTED]
- [[Task]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[atomic_2]] - `imports` [EXTRACTED]
- [[bend()]] - `contains` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[build_bricks()]] - `contains` [EXTRACTED]
- [[chain_of()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[corners_of()]] - `contains` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[distance_error()]] - `contains` [EXTRACTED]
- [[evaluate()]] - `contains` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[grows_at()]] - `contains` [EXTRACTED]
- [[left_of()]] - `contains` [EXTRACTED]
- [[plain()]] - `contains` [EXTRACTED]
- [[spread()]] - `contains` [EXTRACTED]
- [[thread_2]] - `imports` [EXTRACTED]
- [[unit()_1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104