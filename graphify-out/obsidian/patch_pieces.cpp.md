---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# patch_pieces.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/patch_pieces.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp) · 553 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A piece P is the polynomial of degree 3 through 16 places of a part of a patch X / w.
//
// How far it is from the patch: X / w - P = (X - P w) / w. The numerator is a polynomial whose
// degrees are 3 higher, and no value of a polynomial is longer than its longest control point. So
// the longest control point over the least weight is a bound, for every place and not only for
// those that were tried.
//
// How much the second derivatives of half the squared distance can change over it: for a point p
// and the place q of P nearest to it, the second derivative at x is
//
//   Pi . Pj + (P(x) - p) . Pij = Pi . Pj + (P(x) - P(q)) . Pij + (P(q) - p) . Pij
//
// The first two are polynomials in x and q, and what they can be off their middle is at most the
// sum of the sizes of their coefficients, each at the largest its powers can be. The products are
// taken before the sizes, so what stands across each other drops out, and on a round piece the sum
// falls with the square of its size. The last part is bounded for each point (patch_foot).
```

> [!abstract]- Full source (553 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // A piece P is the polynomial of degree 3 through 16 places of a part of a patch X / w.
> //
> // How far it is from the patch: X / w - P = (X - P w) / w. The numerator is a polynomial whose
> // degrees are 3 higher, and no value of a polynomial is longer than its longest control point. So
> // the longest control point over the least weight is a bound, for every place and not only for
> // those that were tried.
> //
> // How much the second derivatives of half the squared distance can change over it: for a point p
> // and the place q of P nearest to it, the second derivative at x is
> //
> //   Pi . Pj + (P(x) - p) . Pij = Pi . Pj + (P(x) - P(q)) . Pij + (P(q) - p) . Pij
> //
> // The first two are polynomials in x and q, and what they can be off their middle is at most the
> // sum of the sizes of their coefficients, each at the largest its powers can be. The products are
> // taken before the sizes, so what stands across each other drops out, and on a round piece the sum
> // falls with the square of its size. The last part is bounded for each point (patch_foot).
> #include "patch_pieces.h"
>
> #include <algorithm>
> #include <cmath>
> #include <limits>
> #include <numeric>
> #include <span>
>
> #include "fieldgeom/core/interval_math.h"
> #include "patch_math.h"
>
> namespace fg::brep {
>
> // Friend of PatchFace.
> class PatchExport {
>  public:
>   PatchExport(const PatchFace& f, double sense, const Vec3& mid, double solid, Pieces& out)
>       : solid_(solid),
>         f_(f),
>         s_(f.surface_),
>         sense_(sense),
>         mid_(mid),
>         out_(out),
>         first_(out.all.size()),
>         root_(static_cast<std::uint32_t>(out.nodes.size())),
>         size_(static_cast<std::size_t>(f.surface_.size())) {
>     // The polynomial that is 1 at kAt[k] and 0 at the other three, by powers of s and by its
>     // control points.
>     for (int k = 0; k < 4; ++k) {
>       double poly[4] = {1.0, 0.0, 0.0, 0.0};
>       int degree = 0;
>       for (int m = 0; m < 4; ++m) {
>         if (m == k) {
>           continue;
>         }
>         const double by = 1.0 / (kAt[k] - kAt[m]);
>         ++degree;
>         for (int i = degree; i >= 0; --i) {
>           poly[i] = by * ((i > 0 ? poly[i - 1] : 0.0) - kAt[m] * poly[i]);
>         }
>       }
>       std::copy(poly, poly + 4, power_[k]);
>       // The control points of a polynomial are its polar form at 3, 2, 1 and 0 times -0.5, the rest
>       // 0.5.
>       for (int i = 0; i < 4; ++i) {
>         const double x[3] = {i > 2 ? 0.5 : -0.5, i > 1 ? 0.5 : -0.5, i > 0 ? 0.5 : -0.5};
>         control_[k][i] = poly[0] + poly[1] * (x[0] + x[1] + x[2]) / 3.0 +
>                          poly[2] * (x[0] * x[1] + x[0] * x[2] + x[1] * x[2]) / 3.0 +
>                          poly[3] * x[0] * x[1] * x[2];
>       }
>       values(s_.du, kAt[k] + 0.5, at_u_[k]);
>       values(s_.dv, kAt[k] + 0.5, at_v_[k]);
>     }
>     raise(s_.du, raise_u_);
>     raise(s_.dv, raise_v_);
>   }
>
>   void run() {
>     const Vec3 size = f_.box_.hi - f_.box_.lo;
>     size_of_face_ = norm(size);
>     // Few points have their nearest place on a face that is small against the solid, so more of
>     // those may be left to the reference.
>     uneven_ =
>         std::clamp(kUneven * 0.05 * solid_ / std::max(size_of_face_, 1e-300), kUneven, kMostUneven);
>     for (const PatchFace::Leaf& l : f_.leaves_) {
>       find_poles(l);
>     }
>     // And a face gets about as many pieces as its share of the solid. One that wants more for its
>     // second derivatives is cut again, less finely: a point near a piece whose second derivatives
>     // change more is found by searching, or else left to the reference.
>     const double share = size_of_face_ / std::max(solid_, size_of_face_);
>     budget_ = std::max(kFewest,
>                        static_cast<std::size_t>(static_cast<double>(kMostPieces) * share * share));
>     for (;;) {
>       over_ = false;
>       for (const PatchFace::Leaf& l : f_.leaves_) {
>         leaf_ = {l.u0, l.u1, l.v0, l.v1};
>         const auto from = f_.points_.begin() + static_cast<std::ptrdiff_t>(l.first);
>         cut(std::vector<Control>(from, from + static_cast<std::ptrdiff_t>(size_)), leaf_, 0, l.cut);
>         if (over_) {
>           break;
>         }
>       }
>       if (!over_) {
>         break;
>       }
>       uneven_ = uneven_ > kLooseUneven ? kInf : 4.0 * uneven_;
>       if (uneven_ == kInf) {  // the last time: past kMostPieces nothing is cut any more
>         budget_ = std::numeric_limits<std::size_t>::max();
>       }
>       out_.all.resize(first_);
>       out_.rest.clear();
>       boxes_.clear();
>       errors_.clear();
>       at_side_.clear();
>       steepest_ = 0.0F;
>     }
>     for (const std::size_t i : at_side_) {
>       out_.all[i].stretch = steepest_;
>     }
>     trim();
>     std::vector<std::uint32_t> order(boxes_.size());
>     std::iota(order.begin(), order.end(), 0U);
>     if (!order.empty()) {
>       const std::size_t parts = std::clamp<std::size_t>(order.size() / kInPart, 1, kMostParts);
>       grow(order, std::max<std::size_t>(order.size() / parts, 1));
>     }
>   }
>
>  private:
>   struct Cubic {
>     Vec3 c[4][4];
>   };
>   // A product of two derivatives: its value in the middle, the most it can differ from that, and
>   // how much of that goes with s and with t.
>   struct Range {
>     double middle = 0.0;
>     double off = 0.0;
>     double with[2] = {0.0, 0.0};
>   };
>   struct Stretch2 {
>     double u0, u1, v0, v1;
>   };
>   static constexpr double kAt[4] = {-0.5, -0.25, 0.25, 0.5};
>   static constexpr int kDeepest = 14;
>   static constexpr std::size_t kMostPieces = 200'000;  // past that nothing is cut any more
>   static constexpr std::size_t kInPart = 256;          // pieces in a part of the face,
>   static constexpr std::size_t kMostParts = 32;        // unless that makes more parts than this
>   static constexpr double kFit = 5e-5;    // cut until a piece is this near to the face,
>   static constexpr double kStill = 2e-4;  // and give up on one that stays farther away than this
>   static constexpr double kInf = std::numeric_limits<double>::infinity();
>   static constexpr double kMostUneven = 0.6;
>   static constexpr double kLooseUneven = 5.0;   // cut once more past that, only to fit the face
>   static constexpr std::size_t kFewest = 1024;  // pieces that any face may have
>   static constexpr double kUneven = 0.15;       // cut until the second derivatives change by less
>
>   static float down(double x) { return IntervalMath<float>::down(static_cast<float>(x)); }
>   static float up(double x) { return IntervalMath<float>::up(static_cast<float>(x)); }
>   static void values(int n, double t, double* to) {
>     const patch::Basis b(n, t);
>     std::copy(b.b[0], b.b[0] + n + 1, to);
>   }
>   // Control point i of degree n and control point a of degree 3 count this much in control point
>   // i + a of their product.
>   static void raise(int n, double (&to)[kMaxSurfaceDegree + 1][4]) {
>     const auto choose = [](int m, int k) {
>       double c = 1.0;
>       for (int i = 0; i < k; ++i) {
>         c = c * (m - i) / (i + 1);
>       }
>       return c;
>     };
>     for (int i = 0; i <= n; ++i) {
>       for (int a = 0; a < 4; ++a) {
>         to[i][a] = choose(n, i) * choose(3, a) / choose(n + 3, i + a);
>       }
>     }
>   }
>
>   // Derivative number a in s and b in t.
>   static Cubic derived(const Cubic& f, int a, int b) {
>     Cubic out;
>     for (int i = a; i < 4; ++i) {
>       for (int j = b; j < 4; ++j) {
>         double by = 1.0;
>         for (int k = 0; k < a; ++k) {
>           by *= i - k;
>         }
>         for (int k = 0; k < b; ++k) {
>           by *= j - k;
>         }
>         out.c[i - a][j - b] = by * f.c[i][j];
>       }
>     }
>     return out;
>   }
>   // How far a place is from the one in the middle at most.
>   static double spread(const Cubic& f) {
>     double sum = 0.0;
>     for (int i = 0; i < 4; ++i) {
>       for (int j = 0; j < 4; ++j) {
>         sum += i + j > 0 ? std::ldexp(norm(f.c[i][j]), -i - j) : 0.0;
>       }
>     }
>     return sum;
>   }
>   static Range product(const Cubic& f, const Cubic& g) {
>     double sum[7][7] = {};
>     for (int k = 0; k < 256; ++k) {
>       sum[k / 64 + k / 4 % 4][k / 16 % 4 + k % 4] +=
>           dot(f.c[k / 64][k / 16 % 4], g.c[k / 4 % 4][k % 4]);
>     }
>     Range out{sum[0][0], 0.0, {}};
>     for (int k = 1; k < 49; ++k) {
>       const double one = std::ldexp(std::fabs(sum[k / 7][k % 7]), -(k / 7) - k % 7);
>       out.off += one;
>       out.with[0] += k / 7 > 0 ? one : 0.0;
>       out.with[1] += k % 7 > 0 ? one : 0.0;
>     }
>     return out;
>   }
>   // The most that a place of f, from the middle, times any of g can be.
>   static double across(const Cubic& f, const Cubic& g) {
>     double sum = 0.0;
>     for (int k = 16; k < 256; ++k) {
>       sum += std::ldexp(std::fabs(dot(f.c[k / 64][k / 16 % 4], g.c[k / 4 % 4][k % 4])),
>                         -(k / 64) - k / 16 % 4 - k / 4 % 4 - k % 4);
>     }
>     return sum;
>   }
>
>   // The polynomial through 16 places, about `centre`, and how far from the patch it can be.
>   Cubic fit(const std::vector<Control>& c, const Vec3& centre, double& off) const {
>     const auto columns = static_cast<std::size_t>(s_.dv) + 1;
>     std::vector<Control> near(c);  // about the centre
>     double least = std::numeric_limits<double>::infinity();
>     for (Control& k : near) {
>       k = {k.x - centre.x * k.w, k.y - centre.y * k.w, k.z - centre.z * k.w, k.w};
>       least = std::min(least, k.w);
>     }
>     Cubic out;
>     Vec3 control[4][4];
>     for (int k = 0; k < 16; ++k) {
>       Control sum{0.0, 0.0, 0.0, 0.0};
>       for (std::size_t i = 0; i < size_; ++i) {
>         patch::add(sum, at_u_[k / 4][i / columns] * at_v_[k % 4][i % columns], near[i]);
>       }
>       const Vec3 at = patch::place(sum);
>       for (int m = 0; m < 16; ++m) {
>         Vec3& p = out.c[m / 4][m % 4];
>         p = p + (power_[k / 4][m / 4] * power_[k % 4][m % 4]) * at;
>         Vec3& q = control[m / 4][m % 4];
>         q = q + (control_[k / 4][m / 4] * control_[k % 4][m % 4]) * at;
>       }
>     }
>     Vec3 rest[(kMaxSurfaceDegree + 4) * (kMaxSurfaceDegree + 4)];
>     const std::size_t row = columns + 3;
>     for (std::size_t i = 0; i < size_; ++i) {
>       const Control& k = near[i];
>       for (std::size_t m = 0; m < 16; ++m) {
>         const double by = raise_u_[i / columns][m / 4] * raise_v_[i % columns][m % 4];
>         const Vec3 d = Vec3{k.x, k.y, k.z} - k.w * control[m / 4][m % 4];
>         Vec3& to = rest[(i / columns + m / 4) * row + i % columns + m % 4];
>         to = to + by * d;
>       }
>     }
>     off = 0.0;
>     for (std::size_t i = 0; i < (static_cast<std::size_t>(s_.du) + 4) * row; ++i) {
>       off = std::max(off, norm(rest[i]));
>     }
>     off = off / least;
>     return out;
>   }
>
>   // Where a side of the surface runs together in one point, as at the poles of a sphere.
>   void find_poles(const PatchFace::Leaf& l) {
>     const int rows = s_.du + 1;
>     const int columns = s_.dv + 1;
>     const bool at_end[4] = {l.u0 <= s_.ku.front(), l.u1 >= s_.ku.back(), l.v0 <= s_.kv.front(),
>                             l.v1 >= s_.kv.back()};
>     for (int end = 0; end < 4; ++end) {
>       if (!at_end[end]) {
>         continue;
>       }
>       const int first = end == 1 ? (rows - 1) * columns : (end == 3 ? columns - 1 : 0);
>       const int step = end < 2 ? 1 : columns;
>       const Control* c = &f_.points_[l.first + static_cast<std::size_t>(first)];
>       const Vec3 pole = patch::place(c[0]);
>       bool together = true;
>       for (int i = 1; i < (end < 2 ? columns : rows); ++i) {
>         together = together && norm(patch::place(c[i * step]) - pole) <= 1e-6 * size_of_face_;
>       }
>       if (together && std::none_of(poles_.begin(), poles_.end(), [&](const Vec3& q) {
>             return norm(q - pole) <= 1e-5 * size_of_face_;
>           })) {
>         poles_.push_back(pole);
>       }
>     }
>   }
>   // Near a pole the second derivatives change a lot over any piece, however small. Few points have
>   // their nearest place there either.
>   double uneven_at(const Vec3& centre) const {
>     double most = uneven_;
>     for (const Vec3& pole : poles_) {
>       const double near = norm(centre - pole) / size_of_face_;
>       most = near < 1e-3 ? kInf : std::max(most, std::min(kMostUneven, 0.1 * kUneven / near));
>     }
>     return most;
>   }
>
>   double flat(double x, int k) const {
>     const std::vector<double>& cuts = k == 0 ? s_.ku : s_.kv;
>     return (x - 0.5 * (cuts.front() + cuts.back())) * f_.scale_[k];
>   }
>
>   // A part of a leaf: one piece, or its two halves.
>   void cut(const std::vector<Control>& c, const Stretch2& r, int depth, bool trimmed) {
>     if (over_ || boxes_.size() > budget_) {
>       over_ = true;
>       return;
>     }
>     if (trimmed && !f_.meets(r.u0, r.u1, r.v0, r.v1)) {
>       if (f_.inside(0.5 * (r.u0 + r.u1), 0.5 * (r.v0 + r.v1)) != Tri::Yes) {
>         return;
>       }
>       trimmed = false;
>     }
>     Box3 box{patch::place(c[0]), patch::place(c[0])};
>     for (const Control& k : c) {
>       const Vec3 q = patch::place(k);
>       box.lo = {std::min(box.lo.x, q.x), std::min(box.lo.y, q.y), std::min(box.lo.z, q.z)};
>       box.hi = {std::max(box.hi.x, q.x), std::max(box.hi.y, q.y), std::max(box.hi.z, q.z)};
>     }
>     const Vec3 centre = 0.5 * (box.lo + box.hi);
>     double off = 0.0;
>     const Cubic at = fit(c, centre, off);
>     // From here on about its own middle.
>     Cubic from = at;
>     from.c[0][0] = Vec3{};
>     const Cubic du = derived(at, 1, 0);
>     const Cubic dv = derived(at, 0, 1);
>     const Cubic second[3] = {derived(at, 2, 0), derived(at, 1, 1), derived(at, 0, 2)};
>     const Range metric[3] = {product(du, du), product(du, dv), product(dv, dv)};
>     const double wide = 2.0 * spread(from);
>     const double e = std::max(metric[0].middle, 1e-300);
>     const double g = std::max(metric[2].middle, 1e-300);
>     const double size[3] = {e, std::sqrt(e * g), g};
>     double vary[3];
>     double loss[3];
>     double score[2] = {0.0, 0.0};  // what gets better by cutting across s, and across t
>     double uneven = 0.0;
>     for (int k = 0; k < 3; ++k) {
>       const double most = norm(second[k].c[0][0]) + spread(second[k]);
>       const Range own = product(from, second[k]);
>       vary[k] = 2.0 * metric[k].off + own.off + across(from, second[k]) +
>                 1e-5 * (std::fabs(metric[k].middle) + wide * most);
>       loss[k] = 2e-6 * most;
>       uneven = std::max(uneven, vary[k] / size[k]);
>       for (int i = 0; i < 2; ++i) {
>         score[i] += (metric[k].with[i] + own.with[i]) / size[k];
>       }
>     }
>     const bool even = uneven < kUneven || uneven < uneven_at(centre);
>     // A place is a sum of 16 numbers that is worked out in 12 steps.
>     const double rounding = 6e-7 * (wide + norm(at.c[0][0]));
>     if (depth < kDeepest && boxes_.size() < kMostPieces &&
>         (off > kFit || rounding > kFit || !even)) {
>       if (even) {  // it does not follow the face: across the way it wants more than 3
>         score[0] = norm(at.c[3][0]) + norm(at.c[3][1]) + norm(at.c[2][0]);
>         score[1] = norm(at.c[0][3]) + norm(at.c[1][3]) + norm(at.c[0][2]);
>         if (off <= kFit) {  // only too large
>           score[0] = e;
>           score[1] = g;
>         }
>       }
>       const int by = score[0] >= score[1] ? 0 : 1;
>       std::vector<Control> low(size_);
>       std::vector<Control> high(size_);
>       patch::halve(c.data(), s_.du, s_.dv, by, low.data(), high.data());
>       Stretch2 one = r;
>       Stretch2 two = r;
>       if (by == 0) {
>         one.u1 = two.u0 = 0.5 * (r.u0 + r.u1);
>       } else {
>         one.v1 = two.v0 = 0.5 * (r.v0 + r.v1);
>       }
>       cut(low, one, depth + 1, trimmed);
>       cut(high, two, depth + 1, trimmed);
>       return;
>     }
>     const double error = off + s_.error + rounding;
>     const Vec3 more{s_.error, s_.error, s_.error};
>     box = {box.lo - more, box.hi + more};
>     if (!(error <= kStill)) {
>       out_.rest.push_back(box);
>       return;
>     }
>     brick::Piece o{};
>     o.x = centre.x;
>     o.y = centre.y;
>     o.z = centre.z;
>     for (int k = 0; k < 16; ++k) {
>       const Vec3& q = at.c[k / 4][k % 4];
>       o.c[k] = {static_cast<float>(q.x), static_cast<float>(q.y), static_cast<float>(q.z)};
>     }
>     const double wide_u = flat(r.u1, 0) - flat(r.u0, 0);
>     const double wide_v = flat(r.v1, 1) - flat(r.v0, 1);
>     o.uv[0] = static_cast<float>(0.5 * (flat(r.u0, 0) + flat(r.u1, 0)));
>     o.uv[1] = static_cast<float>(wide_u);
>     o.uv[2] = static_cast<float>(0.5 * (flat(r.v0, 1) + flat(r.v1, 1)));
>     o.uv[3] = static_cast<float>(wide_v);
>     for (int k = 0; k < 3; ++k) {
>       o.vary[k] = up(vary[k]);
>       o.loss[k] = up(loss[k]);
>     }
>     // A little more than it is here, for a boundary that lies on the piece beside this one. Over
>     // the side of a leaf it can be anything that it is elsewhere on the face.
>     o.stretch = up(1.01 * hypot2((norm(du.c[0][0]) + spread(du)) / wide_u,
>                                  (norm(dv.c[0][0]) + spread(dv)) / wide_v));
>     steepest_ = std::max(steepest_, o.stretch);
>     if (r.u0 <= leaf_.u0 || r.u1 >= leaf_.u1 || r.v0 <= leaf_.v0 || r.v1 >= leaf_.v1) {
>       at_side_.push_back(out_.all.size());
>     }
>     o.sense = static_cast<float>(sense_);
>     o.root = trimmed ? root_ : brick::kNoTrim;
>     o.ends = ((f_.ends_ & 1) != 0 && r.u0 <= s_.ku.front() ? 1U : 0U) |
>              ((f_.ends_ & 2) != 0 && r.u1 >= s_.ku.back() ? 2U : 0U) |
>              ((f_.ends_ & 4) != 0 && r.v0 <= s_.kv.front() ? 4U : 0U) |
>              ((f_.ends_ & 8) != 0 && r.v1 >= s_.kv.back() ? 8U : 0U);
>     out_.all.push_back(o);
>     boxes_.push_back(box);
>     errors_.push_back(error);
>   }
>
>   Box3 around(std::span<const std::uint32_t> some) const {
>     Box3 o = boxes_[some[0]];
>     for (const std::uint32_t i : some) {
>       const Box3& b = boxes_[i];
>       o.lo = {std::min(o.lo.x, b.lo.x), std::min(o.lo.y, b.lo.y), std::min(o.lo.z, b.lo.z)};
>       o.hi = {std::max(o.hi.x, b.hi.x), std::max(o.hi.y, b.hi.y), std::max(o.hi.z, b.hi.z)};
>     }
>     return o;
>   }
>   // The tree over some of the pieces. Every stretch of at most `part` pieces that is not inside
>   // another one becomes a part of the face. 0: they are parts already.
>   std::uint32_t grow(std::span<std::uint32_t> some, std::size_t part) {
>     const Box3 all = around(some);
>     const bool whole = part != 0 && some.size() <= part;
>     std::uint32_t at = 0;
>     if (some.size() == 1) {
>       at = static_cast<std::uint32_t>(first_ + some[0]) | brick::kIsPiece;
>     } else {
>       const Vec3 size = all.hi - all.lo;
>       const auto middle = [&](std::uint32_t i) {
>         const Vec3 m = boxes_[i].lo + boxes_[i].hi;
>         return size.x >= size.y && size.x >= size.z ? m.x : (size.y >= size.z ? m.y : m.z);
>       };
>       const std::size_t half = some.size() / 2;
>       std::nth_element(some.begin(), some.begin() + static_cast<std::ptrdiff_t>(half), some.end(),
>                        [&](std::uint32_t a, std::uint32_t b) { return middle(a) < middle(b); });
>       at = static_cast<std::uint32_t>(out_.tree.size());
>       out_.tree.emplace_back();
>       const std::span<std::uint32_t> sides[2] = {some.first(half), some.subspan(half)};
>       for (int k = 0; k < 2; ++k) {
>         const Box3 box = around(sides[k]);
>         const std::uint32_t child = grow(sides[k], whole ? 0 : part);
>         brick::PieceNode& node = out_.tree[at];
>         const Vec3 lo = box.lo - mid_;
>         const Vec3 hi = box.hi - mid_;
>         node.lo[k] = {down(lo.x), down(lo.y), down(lo.z)};
>         node.hi[k] = {up(hi.x), up(hi.y), up(hi.z)};
>         node.child[k] = child;
>       }
>     }
>     if (whole) {
>       double error = 0.0;
>       for (const std::uint32_t i : some) {
>         error = std::max(error, errors_[i]);
>       }
>       out_.parts.push_back({at, error, all});
>     }
>     return at;
>   }
>
>   // The boundary, with its sides in the order in which the nodes list them.
>   void trim() {
>     const auto first = static_cast<std::uint32_t>(out_.sides.size());
>     // What float32 does to a place in the plane of the parameters.
>     const double loss =
>         2.5e-7 * (std::fabs(flat(s_.ku.back(), 0)) + std::fabs(flat(s_.kv.back(), 1)));
>     std::vector<std::uint32_t> now(f_.sides_.size());
>     for (std::size_t i = 0; i < f_.side_order_.size(); ++i) {
>       now[f_.side_order_[i]] = first + static_cast<std::uint32_t>(i);
>     }
>     for (const std::uint32_t i : f_.side_order_) {
>       const PatchFace::Side& e = f_.sides_[i];
>       brick::TrimSide to{};
>       for (int k = 0; k < 2; ++k) {
>         to.a[k] = static_cast<float>(flat(e.a[k], k));
>         to.b[k] = static_cast<float>(flat(e.b[k], k));
>       }
>       to.band = up(e.band + loss);
>       to.before = e.before == kNoIndex ? brick::kNoTrim : now[e.before];
>       to.after = e.after == kNoIndex ? brick::kNoTrim : now[e.after];
>       out_.sides.push_back(to);
>     }
>     for (const PatchFace::Node2& n : f_.side_nodes_) {
>       brick::TrimNode to{};
>       for (int k = 0; k < 2; ++k) {
>         to.lo[k] = down(flat(n.lo[k], k));
>         to.hi[k] = up(flat(n.hi[k], k));
>         to.child[k] = n.child[k] == kNoIndex ? brick::kNoTrim : root_ + n.child[k];
>       }
>       to.band = up(n.band + loss);
>       to.first = first + n.first;
>       to.count = n.count;
>       out_.nodes.push_back(to);
>     }
>   }
>
>   double solid_;
>   const PatchFace& f_;
>   const PatchSurface& s_;
>   double sense_;
>   Vec3 mid_;
>   Pieces& out_;
>   std::size_t first_;                 // its first piece
>   std::vector<Box3> boxes_;           // of its pieces
>   std::vector<double> errors_;        // and how far they may be off
>   Stretch2 leaf_{};                   // the one that is being cut
>   std::vector<std::size_t> at_side_;  // the pieces at the sides of their leaves
>   float steepest_ = 0.0F;
>   std::vector<Vec3> poles_;
>   double uneven_ = kUneven;
>   std::size_t budget_ = kMostPieces;
>   bool over_ = false;
>   double size_of_face_ = 0.0;
>   std::uint32_t root_;
>   std::size_t size_;
>   double power_[4][4];
>   double control_[4][4];
>   double at_u_[4][kMaxSurfaceDegree + 1];
>   double at_v_[4][kMaxSurfaceDegree + 1];
>   double raise_u_[kMaxSurfaceDegree + 1][4];
>   double raise_v_[kMaxSurfaceDegree + 1][4];
> };
>
> void cut_into_pieces(const PatchFace& face, double sense, const Vec3& mid, double solid,
>                      Pieces& out) {
>   out.parts.clear();
>   out.rest.clear();
>   PatchExport(face, sense, mid, solid, out).run();
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[PatchExport]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cut_into_pieces()]] - `contains` [EXTRACTED]
- [[interval_math.h]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[numeric]] - `imports` [EXTRACTED]
- [[patch_math.h]] - `imports` [EXTRACTED]
- [[patch_pieces.h]] - `imports` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185