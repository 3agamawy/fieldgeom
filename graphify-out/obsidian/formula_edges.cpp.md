---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# formula_edges.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/compile/formula_edges.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp) · 721 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-08 · `3dae35261` · Exact distances at edges from a design's formula, and a map of which shapes matter where

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The edges of a design (prim/formula_edges.h): where the smooth faces of two shapes meet, cut to
// where that is on the part. Lines and circles have a closed form. A curve is cut by going along
// it: as far from the part's surface as the formula says, nothing of it can be an edge. So nothing
// is left out by mistake. At worst a piece is kept that is no edge, and then a distance near it
// stays a bound.
//
// Surfaces that touch without crossing, like a fillet and the face it runs into, need no edge: a
// nearest place there is also the nearest place on either face.
```

> [!abstract]- Full source (721 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The edges of a design (prim/formula_edges.h): where the smooth faces of two shapes meet, cut to
> // where that is on the part. Lines and circles have a closed form. A curve is cut by going along
> // it: as far from the part's surface as the formula says, nothing of it can be an edge. So nothing
> // is left out by mistake. At worst a piece is kept that is no edge, and then a distance near it
> // stays a bound.
> //
> // Surfaces that touch without crossing, like a fillet and the face it runs into, need no edge: a
> // nearest place there is also the nearest place on either face.
> #include <algorithm>
> #include <cmath>
> #include <numbers>
>
> #include "fieldgeom/compile/formula.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::compile {
> namespace {
>
> namespace f = prim::formula;
>
> constexpr double kParallel = 1e-9;  // directions that differ by less are the same
> constexpr double kTouch = 1e-8;     // surfaces that overlap by less only touch
> constexpr double kStop = 1e-5;      // closer to the surface than this a curve counts as on it
> constexpr std::size_t kMostEdges = 4096;
>
> struct Surface {
>   enum Kind { kPlane, kCylinder, kCone, kBall, kRing } kind;
>   Vec3 c;          // a point of the plane, the centre, or the tip of the cone
>   Vec3 n;          // normal or axis. A cone opens along it
>   double r = 0.0;  // radius. Cone: the radius one millimetre from the tip
>   double tube = 0.0;
>   std::uint32_t step = 0;
>   std::uint32_t face = 0;
> };
>
> class Finder {
>  public:
>   Finder(const Program& program, Formula& formula)
>       : formula_(formula), view_(formula.view()), box_(program.bounds) {
>     view_.edges = nullptr;
>     view_.edge_count = 0;
>     all_ = f::all_steps(view_);
>   }
>
>   bool run() {
>     if (!std::isfinite(norm(box_.hi - box_.lo))) return false;
>     size_ = norm(box_.hi - box_.lo);
>     middle_ = 0.5 * (box_.lo + box_.hi);
>     for (std::uint32_t i = 0; i < formula_.steps.size(); ++i) {
>       const f::Step& s = formula_.steps[i];
>       if (s.op == f::kOffset) return false;
>       if (s.op <= f::kMaxLeaf) add(i);
>     }
>     const std::size_t n = surfaces_.size();
>     near_.assign(n * n, view_.count > f::kMostActive ? 1 : 0);
>     if (view_.count <= f::kMostActive) {
>       std::vector<std::uint32_t> all(n);
>       for (std::uint32_t i = 0; i < n; ++i) all[i] = i;
>       find_pairs(middle_, 0.5 * (box_.hi - box_.lo) + Vec3{1e-3, 1e-3, 1e-3}, all_, all);
>     }
>     for (std::size_t a = 0; a < n; ++a) {
>       for (std::size_t b = a + 1; b < n; ++b) {
>         if (near_[a * n + b] == 0) continue;
>         if (!meet(surfaces_[a], surfaces_[b])) meet_somehow(surfaces_[a], surfaces_[b]);
>         if (formula_.edges.size() > kMostEdges) return false;
>       }
>     }
>     return true;
>   }
>
>  private:
>   // ------------------------------------------------------------------------------- the faces
>   void add(std::uint32_t i) {
>     const f::Step& step = formula_.steps[i];
>     const Formula::Shape& s = formula_.shapes[i];
>     const Vec3 at{s.at[0], s.at[1], s.at[2]};
>     const Vec3 axis[3] = {{s.turn[0][0], s.turn[0][1], s.turn[0][2]},
>                           {s.turn[1][0], s.turn[1][1], s.turn[1][2]},
>                           {s.turn[2][0], s.turn[2][1], s.turn[2][2]}};
>     const auto put = [&](Surface::Kind kind, Vec3 c, Vec3 n, double r, double tube,
>                          std::uint32_t face) {
>       if (((step.open >> face) & 1U) == 0U || face >= 18U) {
>         surfaces_.push_back({kind, c, n, r, tube, i, face});
>       }
>     };
>     const double* k = s.k;
>     switch (s.kind) {
>       case 0: {
>         const Vec3 n = k[0] * axis[0] + k[1] * axis[1] + k[2] * axis[2];
>         put(Surface::kPlane, at + k[3] * n, n, 0.0, 0.0, 0);
>         break;
>       }
>       case 1:
>         put(Surface::kBall, at, axis[2], k[0], 0.0, 0);
>         break;
>       case 2:
>         for (std::uint32_t face = 0; face < 6; ++face) {
>           const Vec3 n = ((face & 1U) != 0U ? 1.0 : -1.0) * axis[face / 2U];
>           put(Surface::kPlane, at + k[face / 2U] * n, n, 0.0, 0.0, face);
>         }
>         break;
>       case 3:
>         put(Surface::kCylinder, at, axis[2], k[0], 0.0, 0);
>         put(Surface::kPlane, at - k[1] * axis[2], -1.0 * axis[2], 0.0, 0.0, 1);
>         put(Surface::kPlane, at + k[1] * axis[2], axis[2], 0.0, 0.0, 2);
>         break;
>       case 4:
>         put(Surface::kCylinder, at, axis[2], k[0], 0.0, 0);
>         put(Surface::kBall, at - k[1] * axis[2], axis[2], k[0], 0.0, 1);
>         put(Surface::kBall, at + k[1] * axis[2], axis[2], k[0], 0.0, 2);
>         break;
>       case 5: {
>         const double slope = (k[1] - k[0]) / (2.0 * k[2]);
>         if (std::fabs(slope) < kParallel) {
>           put(Surface::kCylinder, at, axis[2], k[0], 0.0, 0);
>         } else {
>           const Vec3 tip = at + (-k[2] - k[0] / slope) * axis[2];
>           put(Surface::kCone, tip, (slope > 0.0 ? 1.0 : -1.0) * axis[2], std::fabs(slope), 0.0, 0);
>           if (k[0] <= 0.0 || k[1] <= 0.0) point(tip, (slope > 0.0 ? 1.0 : -1.0) * axis[2], i);
>         }
>         if (k[0] > 0.0) put(Surface::kPlane, at - k[2] * axis[2], -1.0 * axis[2], 0.0, 0.0, 1);
>         if (k[1] > 0.0) put(Surface::kPlane, at + k[2] * axis[2], axis[2], 0.0, 0.0, 2);
>         break;
>       }
>       case 6:
>         put(Surface::kRing, at, axis[2], k[0], k[1], 0);
>         break;
>       default:
>         plate(i, step, s, at, axis);
>         break;
>     }
>   }
>   void plate(std::uint32_t i, const f::Step& step, const Formula::Shape& s, Vec3 at,
>              const Vec3* axis) {
>     const double* k = s.k;
>     const auto put = [&](Surface::Kind kind, Vec3 c, Vec3 n, double r, double tube,
>                          std::uint32_t face) {
>       for (const Surface& old : surfaces_) {  // a slot has the same corner twice
>         if (old.step == i && old.kind == kind && kind != Surface::kPlane &&
>             norm(old.c - c) < kTouch && std::fabs(dot(old.n, n)) > 0.5) {
>           return;
>         }
>       }
>       surfaces_.push_back({kind, c, n, r, tube, i, face});
>     };
>     const bool low = (step.open & 1U) == 0U;
>     if (low) put(Surface::kPlane, at - k[2] * axis[2], -1.0 * axis[2], 0.0, 0.0, 0);
>     if ((step.open & 2U) == 0U) put(Surface::kPlane, at + k[2] * axis[2], axis[2], 0.0, 0.0, 1);
>     const Vec3 floor = at - (k[2] - s.round) * axis[2];
>     for (std::uint32_t side = 0; side < 4; ++side) {
>       const int along = side < 2 ? 1 : 0;  // the straight side goes along this one
>       const int out = 1 - along;
>       if (k[along] <= 0.0) continue;
>       const Vec3 n = ((side & 1U) != 0U ? 1.0 : -1.0) * axis[out];
>       put(Surface::kPlane, at + (k[out] + k[3]) * n, n, 0.0, 0.0, 2 + side);
>       if (s.round > 0.0 && low) {
>         put(Surface::kCylinder, floor + (k[out] + k[3] - s.round) * n, axis[along], s.round, 0.0,
>             10 + side);
>       }
>     }
>     for (std::uint32_t corner = 0; corner < 4; ++corner) {
>       const Vec3 to = ((corner & 1U) != 0U ? k[0] : -k[0]) * axis[0] +
>                       ((corner & 2U) != 0U ? k[1] : -k[1]) * axis[1];
>       put(Surface::kCylinder, at + to, axis[2], k[3], 0.0, 6 + corner);
>       if (s.round > 0.0 && low) {
>         const double ring = k[3] - s.round;
>         if (ring > 1e-9 * k[3]) {
>           put(Surface::kRing, floor + to, axis[2], ring, s.round, 14 + corner);
>         } else {
>           put(Surface::kBall, floor + to, axis[2], s.round, 0.0, 14 + corner);
>         }
>       }
>     }
>   }
>
>   // ------------------------------------------------------------------ which faces can meet
>   // Two faces meet on the part only where both of their shapes matter. Splits space until a piece
>   // has no new pair, or is small. `in` and `faces`: what matters in a piece that holds this one.
>   void find_pairs(Vec3 c, Vec3 half, const f::Active& in, const std::vector<std::uint32_t>& faces) {
>     const double reach = norm(half);
>     f::Plain value{};
>     const f::Active now = f::active_in(view_, f::point(view_, c.x, c.y, c.z),
>                                        static_cast<float>(1.001 * reach), in, value);
>     if (static_cast<double>(f::max_of(value.lo, -value.hi)) > reach) return;
>     std::vector<std::uint32_t> here;
>     for (const std::uint32_t i : faces) {
>       const Surface& s = surfaces_[i];
>       if (((now.run >> s.step) & 1U) != 0U && far_from(s, c) <= reach) here.push_back(i);
>     }
>     const std::size_t n = surfaces_.size();
>     const bool small = reach < size_ / 12.0;
>     bool more = false;
>     for (std::size_t a = 0; a < here.size() && (small || !more); ++a) {
>       for (std::size_t b = a + 1; b < here.size(); ++b) {
>         char& pair = near_[here[a] * n + here[b]];
>         more = more || pair == 0;
>         if (small) pair = 1;
>       }
>     }
>     if (small || !more) return;
>     const bool x = half.x >= half.y && half.x >= half.z;
>     const bool y = !x && half.y >= half.z;
>     const Vec3 to{x ? 0.5 * half.x : 0.0, y ? 0.5 * half.y : 0.0, x || y ? 0.0 : 0.5 * half.z};
>     for (const double side : {-1.0, 1.0}) find_pairs(c + side * to, half - to, now, here);
>   }
>
>   // --------------------------------------------------------------- going along a curve
>   // Nothing within this distance of w is on the faces of both steps and on the part. At most 0: w
>   // may be. `in`: the steps that matter around there.
>   double clear_of(Vec3 w, std::uint32_t a, std::uint32_t b, const f::Active& in) const {
>     const f::Point p = f::point(view_, w.x, w.y, w.z);
>     double most = 0.0;
>     for (const std::uint32_t i : {a, b}) {
>       const f::Step& l = formula_.steps[i];
>       const f::V q = f::into(l, p);
>       most = std::max(most,
>                       static_cast<double>(f::abs_of(f::distance(l, q)) - 1.01F * f::off_at(l, q)));
>     }
>     if (most > 1e-2) return most;
>     f::Plain s{};
>     f::run(view_, p, in, s);
>     return std::max(most, static_cast<double>(f::max_of(s.lo, -s.hi)));
>   }
>   // The same for a ball around w in which only some steps matter. Both faces have to.
>   double clear_around(Vec3 w, std::uint32_t a, std::uint32_t b, double reach,
>                       const f::Active& in) const {
>     const double clear = clear_of(w, a, b, in);
>     if (clear >= reach || view_.count > f::kMostActive) return clear;
>     return both(active(w, reach, in), a, b) ? clear : reach;
>   }
>   f::Active active(Vec3 w, double reach, const f::Active& in) const {
>     f::Plain value{};
>     return f::active_in(view_, f::point(view_, w.x, w.y, w.z), static_cast<float>(1.001 * reach),
>                         in, value);
>   }
>   static bool both(const f::Active& in, std::uint32_t a, std::uint32_t b) {
>     return ((in.run >> a) & (in.run >> b) & 1U) != 0U;
>   }
>
>   // How far w is at least from the face itself, where its surface goes on beyond it.
>   double off_face(const Surface& f, Vec3 w) const {
>     const Formula::Shape& s = formula_.shapes[f.step];
>     const std::uint32_t open = formula_.steps[f.step].open;
>     const double d[3] = {w.x - s.at[0], w.y - s.at[1], w.z - s.at[2]};
>     double q[3];
>     for (int i = 0; i < 3; ++i) {
>       q[i] = s.turn[i][0] * d[0] + s.turn[i][1] * d[1] + s.turn[i][2] * d[2];
>     }
>     const double* k = s.k;
>     double off = 0.0;
>     // x is beyond `end`, unless that end (a bit of `open`) goes on.
>     const auto up_to = [&](double x, double end, std::uint32_t bit) {
>       if (((open >> bit) & 1U) == 0U) off = std::max(off, x - end);
>     };
>     const double rho = hypot2(q[0], q[1]);
>     switch (s.kind) {
>       case 2:
>         for (std::uint32_t i = 0; i < 3; ++i) {
>           if (i == f.face / 2U) continue;
>           up_to(-q[i], k[i], 2U * i);
>           up_to(q[i], k[i], 2U * i + 1U);
>         }
>         return off;
>       case 3:
>       case 5: {
>         const double half = s.kind == 3 ? k[1] : k[2];
>         if (f.face == 0U) {
>           up_to(-q[2], half, 1U);
>           up_to(q[2], half, 2U);
>           return off;
>         }
>         return std::max(0.0, rho - (s.kind == 3 || f.face == 1U ? k[0] : k[1]));
>       }
>       case f::kPlate:
>         break;
>       default:
>         return 0.0;
>     }
>     const double a = std::fabs(q[0]) - k[0];
>     const double b = std::fabs(q[1]) - k[1];
>     if (f.face < 2U) {
>       const double outline = (a > 0.0 && b > 0.0 ? hypot2(a, b) : std::max(a, b)) - k[3];
>       return std::max(0.0, outline + (f.face == 0U ? s.round : 0.0));
>     }
>     const bool round = f.face >= 10U;
>     const std::uint32_t part = round ? f.face - 8U : f.face;
>     if (round) {
>       off = std::max(off, q[2] + k[2] - s.round);
>     } else {
>       up_to(q[2], k[2], 1U);
>       up_to(-q[2], k[2] - s.round, 0U);
>     }
>     if (part < 4U) return std::max(off, b);
>     if (part < 6U) return std::max(off, a);
>     // A corner. Two of them are one where the plate has no straight side between them.
>     if (k[0] > 0.0) off = std::max(off, k[0] - (((part - 6U) & 1U) != 0U ? q[0] : -q[0]));
>     if (k[1] > 0.0) off = std::max(off, k[1] - (((part - 6U) & 2U) != 0U ? q[1] : -q[1]));
>     return off;
>   }
>
>   struct Piece {
>     double from, to;
>   };
>   // The pieces of a curve that can be edges. `at`: the place after so many millimetres.
>   template <class At>
>   std::vector<Piece> walk(const At& at, double length, const Surface& a, const Surface& b) const {
>     std::vector<Piece> kept;
>     const double hop = std::max(length / 24.0, 4.0 * kStop);
>     // What matters on the stretch that was asked about last.
>     const bool many = view_.count > f::kMostActive;
>     const double stretch = many ? length : length / 6.0;
>     double middle = -length;
>     f::Active in = all_;
>     const auto clear_at = [&](double s, double reach) {
>       const Vec3 w = at(s);
>       const double off = std::max(off_face(a, w), off_face(b, w));
>       if (off > 1e-2) return off;
>       if (!many && std::fabs(s - middle) > 0.5 * stretch) {
>         middle = s;
>         in = active(w, 0.5 * stretch + 2.0 * reach, all_);
>       }
>       if (!many && !both(in, a.step, b.step)) return std::max(off, reach);
>       return std::max(off, clear_around(w, a.step, b.step, reach, in));
>     };
>     double s = 0.0;
>     double last = 0.0;  // the last place that counts as on the part
>     bool on = false;
>     while (true) {
>       const double clear = clear_at(s, 0.25 * hop);
>       if (clear <= kStop) {
>         if (!on) kept.push_back({s, s});
>         on = true;
>         last = s;
>         kept.back().to = s;
>         if (s >= length) break;
>         s = std::min(length, s + hop);
>         continue;
>       }
>       if (on) {  // the piece ends between `last` and here
>         double end = s - clear;
>         while (end > last) {
>           const double more = clear_at(end, 2.0 * kStop);
>           if (more <= kStop) break;
>           end -= more;
>         }
>         kept.back().to = std::max(end, last);
>         on = false;
>       }
>       if (s >= length) break;
>       s = std::min(length, s + clear);
>     }
>     return kept;
>   }
>
>   void line(Vec3 c, Vec3 n, const Surface& a, const Surface& b) {
>     // Only where it can be in the box of the part.
>     c = c + dot(middle_ - c, n) * n;
>     const double off = norm(middle_ - c);
>     const double reach = 0.5 * size_ + 1e-3;
>     if (off >= reach) return;
>     const double half = std::sqrt(reach * reach - off * off);
>     const Vec3 start = c - half * n;
>     for (const Piece& p : walk([&](double s) { return start + s * n; }, 2.0 * half, a, b)) {
>       f::Edge e = blank(start + 0.5 * (p.from + p.to) * n, f::kLine, a, b);
>       e.radius = static_cast<float>(0.5 * (p.to - p.from) * (1.0 + 1e-7) + 1e-7);
>       set(e.axis, n);
>       const Vec3 m = start + 0.5 * (p.from + p.to) * n;
>       set(e.into, corner(m, a, b));
>       formula_.edges.push_back(e);
>     }
>   }
>   void circle(Vec3 c, Vec3 n, double r, const Surface& a, const Surface& b) {
>     if (!(r > 1e-9)) return;
>     const Vec3 x = across(n);
>     const Vec3 y = cross(n, x);
>     const auto to = [&](double angle) { return std::cos(angle) * x + std::sin(angle) * y; };
>     const double all = 2.0 * std::numbers::pi * r;
>     std::vector<Piece> kept = walk([&](double s) { return c + r * to(s / r); }, all, a, b);
>     if (kept.size() > 1 && kept.front().from <= 0.0 && kept.back().to >= all) {
>       kept.front().from = kept.back().from - all;  // it goes on over the start
>       kept.pop_back();
>     }
>     for (const Piece& p : kept) {
>       f::Edge e = blank(c, f::kArc, a, b);
>       e.radius = static_cast<float>(r);
>       set(e.axis, n);
>       const Vec3 u = to(0.5 * (p.from + p.to) / r);
>       set(e.x, u);
>       const double half = 0.5 * (p.to - p.from) / r + 1e-7;
>       const bool full = half >= std::numbers::pi - 1e-6;
>       e.cos = full ? f::kAllAround : static_cast<float>(std::cos(half));
>       e.sin = full ? 0.0F : static_cast<float>(std::sin(half));
>       const Vec3 in = corner(c + r * u, a, b);
>       set(e.into, {dot(in, u), dot(in, n), 0.0});
>       formula_.edges.push_back(e);
>     }
>   }
>   void point(Vec3 c, Vec3 into, std::uint32_t step) {
>     if (clear_of(c, step, step, all_) > kStop) return;
>     Surface s{Surface::kCone, c, into, 0.0, 0.0, step, 0};
>     f::Edge e = blank(c, f::kLine, s, s);
>     set(e.axis, into);
>     set(e.into, into);
>     formula_.edges.push_back(e);
>   }
>
>   f::Edge blank(Vec3 at, f::EdgeKind kind, const Surface& a, const Surface& b) const {
>     f::Edge e{};
>     const double d[3] = {at.x - view_.centre[0], at.y - view_.centre[1], at.z - view_.centre[2]};
>     for (int i = 0; i < 3; ++i) {
>       e.at[i] = static_cast<float>(d[i]);
>       e.rest[i] = static_cast<float>(d[i] - static_cast<double>(e.at[i]));
>     }
>     e.kind = kind;
>     e.cos = kind == f::kSpace ? f::kNoEdge : f::kNoArc;
>     e.step = a.step;
>     e.face = a.face;
>     e.other = b.step;
>     return e;
>   }
>   static void set(float* out, Vec3 v) {
>     out[0] = static_cast<float>(v.x);
>     out[1] = static_cast<float>(v.y);
>     out[2] = static_cast<float>(v.z);
>   }
>   static Vec3 across(Vec3 n) {
>     const Vec3 a = std::fabs(n.x) < 0.6 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 1.0, 0.0};
>     const Vec3 x = cross(n, a);
>     return (1.0 / norm(x)) * x;
>   }
>
>   static Vec3 normal(const Surface& s, Vec3 p) {
>     const double h = dot(p - s.c, s.n);
>     const Vec3 flat = p - s.c - h * s.n;
>     const double far = norm(flat);
>     Vec3 n = s.n;
>     switch (s.kind) {
>       case Surface::kPlane:
>         return n;
>       case Surface::kBall:
>         n = p - s.c;
>         break;
>       case Surface::kCylinder:
>         n = flat;
>         break;
>       case Surface::kCone:
>         n = (far > 0.0 ? 1.0 / far : 0.0) * flat - s.r * s.n;
>         break;
>       case Surface::kRing:
>         n = p - s.c - (far > 0.0 ? s.r / far : 0.0) * flat;
>         break;
>     }
>     const double one = norm(n);
>     return one > 0.0 ? (1.0 / one) * n : s.n;
>   }
>   // How far p is from the whole surface.
>   static double far_from(const Surface& s, Vec3 p) {
>     const double h = dot(p - s.c, s.n);
>     const double far = norm(p - s.c - h * s.n);
>     switch (s.kind) {
>       case Surface::kPlane:
>         return std::fabs(h);
>       case Surface::kBall:
>         return std::fabs(norm(p - s.c) - s.r);
>       case Surface::kCylinder:
>         return std::fabs(far - s.r);
>       case Surface::kCone: {
>         const double len = hypot2(s.r, 1.0);
>         const double along = (far * s.r + h) / len;
>         return along > 0.0 ? std::fabs(far - h * s.r) / len : norm(p - s.c);
>       }
>       case Surface::kRing:
>         return std::fabs(hypot2(far - s.r, h) - s.tube);
>     }
>     return 0.0;
>   }
>   // Two faces make four corners around their edge. The way into the one that is different.
>   Vec3 corner(Vec3 m, const Surface& a, const Surface& b) const {
>     const Vec3 na = normal(a, m);
>     const Vec3 nb = normal(b, m);
>     const double c = dot(na, nb);
>     const double h = 2e-5 * std::max(1.0, size_);
>     Vec3 way[4];
>     int metal[4] = {0, 0, 0, 0};
>     int sum = 0;
>     for (int i = 0; i < 4; ++i) {
>       const double sa = (i & 1) != 0 ? 1.0 : -1.0;
>       const double sb = (i & 2) != 0 ? 1.0 : -1.0;
>       way[i] = sa * na + sb * nb;
>       // Between the two faces, not between their normals.
>       const double len = std::sqrt(std::max(1e-12, 2.0 + 2.0 * sa * sb * c));
>       way[i] = (1.0 / len) * way[i];
>       const Vec3 w = m + h * way[i];
>       const f::Slot s = f::run(view_, f::point(view_, w.x, w.y, w.z));
>       metal[i] = s.hi < 0.0F ? 1 : (s.lo > 0.0F ? -1 : 0);
>       sum += metal[i];
>     }
>     for (int i = 0; i < 4; ++i) {
>       if ((sum == -2 && metal[i] == 1) || (sum == 2 && metal[i] == -1)) return way[i];
>     }
>     return {0.0, 0.0, 0.0};
>   }
>
>   // ------------------------------------------------------------------------- where two faces meet
>   // False: they may meet in a curve that is no line and no circle.
>   bool meet(const Surface& a, const Surface& b) {
>     if (a.kind > b.kind) return meet(b, a);
>     if (a.kind == Surface::kPlane) return meet_plane(a, b);
>     if (a.kind == Surface::kBall && b.kind == Surface::kBall) {
>       const Vec3 d = b.c - a.c;
>       const double far = norm(d);
>       if (far > kTouch) around(a.c, (1.0 / far) * d, a, b);
>       return true;
>     }
>     if (a.kind == Surface::kBall) return meet_turned(b, a);
>     return meet_turned(a, b);
>   }
>   // Neither is a plane, and `a` is no ball.
>   bool meet_turned(const Surface& a, const Surface& b) {
>     const bool ball = b.kind == Surface::kBall;
>     const bool same = ball || norm(cross(a.n, b.n)) < kParallel;
>     const Vec3 d = b.c - a.c;
>     const Vec3 flat = d - dot(d, a.n) * a.n;
>     const double apart = norm(flat);
>     if (same && apart < kTouch) {
>       around(a.c, a.n, a, b);
>       return true;
>     }
>     if (same && !ball && a.kind == Surface::kCylinder && b.kind == Surface::kCylinder) {
>       // Two lines, in the plane through both axes' common normal.
>       const double x = (apart * apart + a.r * a.r - b.r * b.r) / (2.0 * apart);
>       const double yy = a.r * a.r - x * x;
>       if (apart > a.r + b.r - kTouch || apart < std::fabs(a.r - b.r) + kTouch) return true;
>       const Vec3 u = (1.0 / apart) * flat;
>       const Vec3 v = cross(a.n, u);
>       const double y = std::sqrt(std::max(0.0, yy));
>       line(a.c + x * u + y * v, a.n, a, b);
>       line(a.c + x * u - y * v, a.n, a, b);
>       return true;
>     }
>     return false;
>   }
>   bool meet_plane(const Surface& a, const Surface& b) {
>     const double up = dot(b.n, a.n);
>     const double flat = norm(cross(a.n, b.n));
>     const double h = dot(a.c - b.c, a.n);  // from b's centre to the plane
>     switch (b.kind) {
>       case Surface::kPlane: {
>         if (flat < kParallel) return true;
>         const Vec3 n = (1.0 / flat) * cross(a.n, b.n);
>         const double da = dot(a.n, a.c);
>         const double db = dot(b.n, b.c);
>         const double s = flat * flat;
>         line(((da - db * up) / s) * a.n + ((db - da * up) / s) * b.n, n, a, b);
>         return true;
>       }
>       case Surface::kBall:
>         if (std::fabs(h) < b.r - kTouch) {
>           circle(b.c + h * a.n, a.n, std::sqrt(b.r * b.r - h * h), a, b);
>         }
>         return true;
>       case Surface::kCylinder:
>         if (flat < kParallel) {
>           circle(b.c + (h * up) * b.n, b.n, b.r, a, b);
>           return true;
>         }
>         if (std::fabs(up) < kParallel) {
>           if (std::fabs(h) < b.r - kTouch) {
>             const Vec3 side = std::sqrt(b.r * b.r - h * h) * cross(a.n, b.n);
>             line(b.c + h * a.n + side, b.n, a, b);
>             line(b.c + h * a.n - side, b.n, a, b);
>           }
>           return true;
>         }
>         return false;
>       case Surface::kCone:
>         if (flat < kParallel) {
>           const double z = h * up;
>           if (z > 0.0) circle(b.c + z * b.n, b.n, z * b.r, a, b);
>           return true;
>         }
>         return false;
>       case Surface::kRing:
>         if (flat < kParallel) {
>           if (std::fabs(h) < b.tube - kTouch) {
>             const double w = std::sqrt(b.tube * b.tube - h * h);
>             circle(b.c + h * a.n, b.n, b.r + w, a, b);
>             circle(b.c + h * a.n, b.n, b.r - w, a, b);
>           }
>           return true;
>         }
>         if (std::fabs(up) < kParallel && std::fabs(h) < kTouch) {
>           const Vec3 side = cross(a.n, b.n);
>           circle(b.c + b.r * side, a.n, b.tube, a, b);
>           circle(b.c - b.r * side, a.n, b.tube, a, b);
>           return true;
>         }
>         return false;
>     }
>     return false;
>   }
>
>   // Both are turned about the line through c along n: they meet in circles around it. In the
>   // half-plane from that line each of them is a line or a circle.
>   struct Trace {
>     bool round;
>     double r, z;    // a point of the line, or the centre
>     double dr, dz;  // the line's direction
>     double radius;
>   };
>   static Trace trace(const Surface& s, Vec3 c, Vec3 n) {
>     const double z = dot(s.c - c, n);
>     switch (s.kind) {
>       case Surface::kCylinder:
>         return {false, s.r, 0.0, 0.0, 1.0, 0.0};
>       case Surface::kCone: {
>         const double len = hypot2(s.r, 1.0);
>         return {false, 0.0, z, s.r / len, (dot(s.n, n) > 0.0 ? 1.0 : -1.0) / len, 0.0};
>       }
>       case Surface::kRing:
>         return {true, s.r, z, 0.0, 0.0, s.tube};
>       default:
>         return {true, 0.0, z, 0.0, 0.0, s.r};
>     }
>   }
>   void around(Vec3 c, Vec3 n, const Surface& a, const Surface& b) {
>     Trace s = trace(a, c, n);
>     Trace t = trace(b, c, n);
>     const auto put = [&](double r, double z) { circle(c + z * n, n, r, a, b); };
>     if (s.round) std::swap(s, t);
>     if (!s.round && !t.round) {
>       const double det = s.dr * t.dz - s.dz * t.dr;
>       if (std::fabs(det) < kParallel) return;
>       const double at = ((t.r - s.r) * t.dz - (t.z - s.z) * t.dr) / det;
>       put(s.r + at * s.dr, s.z + at * s.dz);
>       return;
>     }
>     if (!s.round) {
>       const double at = (t.r - s.r) * s.dr + (t.z - s.z) * s.dz;
>       const double off = (t.r - s.r) * s.dz - (t.z - s.z) * s.dr;
>       if (std::fabs(off) > t.radius - kTouch) return;
>       const double w = std::sqrt(t.radius * t.radius - off * off);
>       for (const double x : {at - w, at + w}) put(s.r + x * s.dr, s.z + x * s.dz);
>       return;
>     }
>     const double dr = t.r - s.r;
>     const double dz = t.z - s.z;
>     const double far = hypot2(dr, dz);
>     if (far < kTouch || far > s.radius + t.radius - kTouch ||
>         far < std::fabs(s.radius - t.radius) + kTouch) {
>       return;
>     }
>     const double x = (far * far + s.radius * s.radius - t.radius * t.radius) / (2.0 * far);
>     const double y = std::sqrt(std::max(0.0, s.radius * s.radius - x * x));
>     for (const double w : {y, -y}) {
>       put(s.r + (x * dr - w * dz) / far, s.z + (x * dz + w * dr) / far);
>     }
>   }
>
>   // Any other curve: the pieces of space that it can be in.
>   void meet_somehow(const Surface& a, const Surface& b) {
>     if (a.step == b.step) return;  // the faces of one shape meet in lines and circles, or touch
>     struct Part {
>       Vec3 c;
>       Vec3 half;
>     };
>     std::vector<Part> parts{{middle_, 0.5 * (box_.hi - box_.lo) + Vec3{1e-3, 1e-3, 1e-3}}};
>     std::vector<Part> next;
>     while (!parts.empty() && parts.size() <= 48 && norm(parts[0].half) > 0.02) {
>       next.clear();
>       for (const Part& p : parts) {
>         const Vec3 h = p.half;
>         const bool x = h.x >= h.y && h.x >= h.z;
>         const bool y = !x && h.y >= h.z;
>         const Vec3 to{x ? 0.5 * h.x : 0.0, y ? 0.5 * h.y : 0.0, x || y ? 0.0 : 0.5 * h.z};
>         for (const double side : {-1.0, 1.0}) {
>           const Part half{p.c + side * to, h - to};
>           const double reach = norm(half.half);
>           if (std::max({far_from(a, half.c), far_from(b, half.c), off_face(a, half.c),
>                         off_face(b, half.c)}) <= reach &&
>               clear_around(half.c, a.step, b.step, 1.001 * reach, all_) <= reach) {
>             next.push_back(half);
>           }
>         }
>       }
>       parts.swap(next);
>     }
>     for (const Part& p : parts) {
>       f::Edge e = blank(p.c, f::kSpace, a, b);
>       e.step = std::min(a.step, b.step);
>       e.other = std::max(a.step, b.step);
>       e.radius = static_cast<float>(norm(p.half) * (1.0 + 1e-6));
>       formula_.edges.push_back(e);
>     }
>   }
>
>   Formula& formula_;
>   f::View view_;
>   f::Active all_{};
>   Box3 box_;
>   double size_ = 0.0;
>   Vec3 middle_;
>   std::vector<Surface> surfaces_;
>   std::vector<char> near_;  // which two of them can meet
> };
>
> }  // namespace
>
> bool make_edges(const Program& program, Formula& formula) {
>   formula.edges.clear();
>   formula.with_edges = false;
>   formula.with_edges = Finder(program, formula).run();
>   if (!formula.with_edges) formula.edges.clear();
>   formula.spaces =
>       std::ranges::any_of(formula.edges, [](const f::Edge& e) { return e.kind == f::kSpace; });
>   return formula.with_edges;
> }
>
> }  // namespace fg::compile
> ```
<!-- context:end -->

## Connections
- [[Finder]] - `contains` [EXTRACTED]
- [[Formula_14]] - `imports` [EXTRACTED]
- [[Numbers_2]] - `imports` [EXTRACTED]
- [[Surface_1]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[make_edges()]] - `contains` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225