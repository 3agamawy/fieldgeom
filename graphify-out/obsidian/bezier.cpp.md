---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# bezier.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/bezier.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp) · 1,003 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-07 · `7026b5db9` · bezier: an ellipse as rational pieces, and short arcs with a proven distance from the curve
- 2026-12-06 · `1f6297236` · brep: count crossings with curve edges piece by piece
- 2026-12-06 · `725fee9c4` · brep: an edge whose curve is missing or of another kind says both
- 2026-12-06 · `9137e9217` · brep: faces with B-spline, hyperbola or parabola edges are evaluated
- 2026-12-06 · `72672e9dc` · brep: curve kernel for B-spline, hyperbola and parabola edges

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Every polynomial here is in Bernstein form: on [0, 1] it lies between its smallest and its
// largest coefficient, and cutting it in two gives the coefficients of both halves. That is what
// the root finder below rests on. It never changes to powers of t, which lose digits at the
// degrees met here.
```

> [!abstract]- Full source (1,003 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Every polynomial here is in Bernstein form: on [0, 1] it lies between its smallest and its
> // largest coefficient, and cutting it in two gives the coefficients of both halves. That is what
> // the root finder below rests on. It never changes to powers of t, which lose digits at the
> // degrees met here.
> #include "fieldgeom/brep/bezier.h"
>
> #include <algorithm>
> #include <cmath>
> #include <limits>
>
> namespace fg::brep {
> namespace {
>
> constexpr double kInf = std::numeric_limits<double>::infinity();
> constexpr int kTop = static_cast<int>(kMaxCurveDegree);
> // The stationary points of the distance to a piece of degree n are the roots of a polynomial of
> // degree 2 n - 1, and of degree 3 n - 1 when the piece has weights.
> constexpr int kMaxPoly = 3 * kTop - 1;
>
> // Binomial coefficients. Whole numbers below 2^53, so exact.
> struct Pascal {
>   double c[kMaxPoly + 2][kMaxPoly + 2];
>   constexpr Pascal() : c{} {
>     for (int n = 0; n <= kMaxPoly + 1; ++n) {
>       c[n][0] = 1.0;
>       for (int k = 1; k <= n; ++k) {
>         c[n][k] = c[n - 1][k - 1] + (k < n ? c[n - 1][k] : 0.0);
>       }
>     }
>   }
> };
> constexpr Pascal kPascal;
>
> int sign_of(const Interval& v) { return v.lo() > 0.0 ? 1 : (v.hi() < 0.0 ? -1 : 0); }
>
> IVec3 divide(const IVec3& v, const Interval& by) { return {v.x / by, v.y / by, v.z / by}; }
>
> // A lower bound of the distance from p to anything in the box.
> double box_lower(const Box3& b, const Vec3& p) {
>   const double dx = std::max({b.lo.x - p.x, p.x - b.hi.x, 0.0});
>   const double dy = std::max({b.lo.y - p.y, p.y - b.hi.y, 0.0});
>   const double dz = std::max({b.lo.z - p.z, p.z - b.hi.z, 0.0});
>   return std::sqrt(dx * dx + dy * dy + dz * dz) * (1.0 - 1e-14);
> }
>
> // The product of two polynomials, of degree m and n, as one of degree m + n.
> void multiply(const Interval* f, int m, const Interval* g, int n, Interval* out) {
>   for (int k = 0; k <= m + n; ++k) {
>     Interval sum(0.0);
>     for (int i = std::max(0, k - n); i <= std::min(m, k); ++i) {
>       sum += Interval(kPascal.c[m][i] * kPascal.c[n][k - i]) * (f[i] * g[k - i]);
>     }
>     out[k] = sum / Interval(kPascal.c[m + n][k]);
>   }
> }
> // The same for the dot product of two vectors of polynomials.
> void multiply(const IVec3* f, int m, const IVec3* g, int n, Interval* out) {
>   for (int k = 0; k <= m + n; ++k) {
>     Interval sum(0.0);
>     for (int i = std::max(0, k - n); i <= std::min(m, k); ++i) {
>       sum += Interval(kPascal.c[m][i] * kPascal.c[n][k - i]) * dot(f[i], g[k - i]);
>     }
>     out[k] = sum / Interval(kPascal.c[m + n][k]);
>   }
> }
>
> // Cuts a polynomial of degree n at t: `left` is it on [0, t] and `right` on [t, 1], each in its
> // own parameter from 0 to 1. With an interval for t the result holds for every t in it.
> template <class T, int Size>
> void split(const T* c, int n, const Interval& t, T* left, T* right) {
>   T b[Size];
>   std::copy(c, c + n + 1, b);
>   const Interval rest = Interval(1.0) - t;
>   left[0] = b[0];
>   right[n] = b[n];
>   for (int r = 1; r <= n; ++r) {
>     for (int i = 0; i + r <= n; ++i) {
>       b[i] = rest * b[i] + t * b[i + 1];
>     }
>     left[r] = b[0];
>     right[n - r] = b[n - r];
>   }
> }
>
> Interval value(const Interval* c, int n, double t) {
>   Interval b[kMaxPoly + 1];
>   std::copy(c, c + n + 1, b);
>   const Interval at(t);
>   const Interval rest = Interval(1.0) - at;
>   for (int r = 1; r <= n; ++r) {
>     for (int i = 0; i + r <= n; ++i) {
>       b[i] = rest * b[i] + at * b[i + 1];
>     }
>   }
>   return b[0];
> }
>
> // The control points of the part between t0 and t1 of a piece of degree n <= kTop.
> template <class T>
> void restricted(const T* c, int n, double t0, double t1, T* out) {
>   T part[kTop + 1];
>   T rest[kTop + 1];
>   if (t1 < 1.0) {
>     split<T, kTop + 1>(c, n, Interval(t1), part, rest);
>   } else {
>     std::copy(c, c + n + 1, part);
>   }
>   if (t0 > 0.0) {
>     // Where t0 is in the part's own parameter: an interval that contains the exact quotient.
>     split<T, kTop + 1>(part, n, Interval(t0) / Interval(t1), rest, out);
>   } else {
>     std::copy(part, part + n + 1, out);
>   }
> }
>
> // A place where a polynomial may be zero, in the parameter it was given in.
> struct Zero {
>   double lo = 0.0;
>   double hi = 1.0;
>   // Exactly one root lies strictly between lo and hi, and the polynomial changes sign there.
>   // Otherwise the place may hold any number of roots, or none.
>   bool simple = false;
>   double bound = kInf;  // between lo and hi the polynomial is nowhere larger than this in size
> };
>
> // Below this width a part that may hold several roots is given up as one place. Roots that run
> // together are met here: around them the polynomial is too flat to tell them apart.
> constexpr double kTiny = 0x1p-26;
> constexpr int kBudget = 400;  // cuts for one polynomial. What is left then is handed out as it is
>
> class Isolator {
>  public:
>   explicit Isolator(std::vector<Zero>& out) : out_(out) {}
>
>   // Every root in [0, 1] of the polynomial with coefficients c, for every choice of the
>   // coefficients in their intervals, lies in one of the places appended to `out`.
>   void solve(const Interval* c, int n, double t0, double t1) {
>     bool above = true;
>     bool below = true;
>     double bound = 0.0;
>     for (int i = 0; i <= n; ++i) {
>       above = above && c[i].lo() > 0.0;
>       below = below && c[i].hi() < 0.0;
>       bound = std::max({bound, std::fabs(c[i].lo()), std::fabs(c[i].hi())});
>     }
>     if (above || below) {
>       return;  // it lies between its coefficients: no root
>     }
>     if (!(bound < kInf) || n == 0) {
>       out_.push_back({t0, t1, false, bound < kInf ? bound : kInf});
>       return;
>     }
>     bool rising = true;
>     bool falling = true;
>     for (int i = 0; i < n; ++i) {
>       const Interval step = c[i + 1] - c[i];
>       rising = rising && step.lo() > 0.0;
>       falling = falling && step.hi() < 0.0;
>     }
>     if (rising || falling) {
>       one_root(c, n, t0, t1, rising, bound);  // its slope lies between those steps: one sign
>       return;
>     }
>     if (t1 - t0 <= kTiny || --budget_ < 0) {
>       out_.push_back({t0, t1, false, bound});
>       return;
>     }
>     // Cut in two, where the polynomial is certainly not zero if such a place is at hand: a root
>     // on a cut would be met from both sides and could be proven from neither.
>     Interval left[kMaxPoly + 1];
>     Interval right[kMaxPoly + 1];
>     double cut = 0.5;
>     split<Interval, kMaxPoly + 1>(c, n, Interval(cut), left, right);
>     for (const double other : {0.375, 0.625}) {
>       if (sign_of(left[n]) != 0) {
>         break;
>       }
>       cut = other;
>       split<Interval, kMaxPoly + 1>(c, n, Interval(cut), left, right);
>     }
>     const double middle = t0 + cut * (t1 - t0);  // exact: all three are sums of few powers of two
>     solve(left, n, t0, middle);
>     solve(right, n, middle, t1);
>   }
>
>  private:
>   // The root of a polynomial that rises or falls all the way, found on the middles of its
>   // coefficients. Newton's steps, and halving whenever a step leaves the part known to hold it.
>   static double locate(const double* c, int n, bool rising) {
>     double lo = 0.0;
>     double hi = 1.0;
>     double x = 0.5;
>     if ((c[0] < 0.0) != (c[n] < 0.0) && c[0] != c[n]) {
>       x = std::clamp(c[0] / (c[0] - c[n]), 0.0, 1.0);
>     }
>     double b[kMaxPoly + 1];
>     for (int round = 0; round < 80; ++round) {
>       std::copy(c, c + n + 1, b);
>       for (int r = 1; r < n; ++r) {
>         for (int i = 0; i + r <= n; ++i) {
>           b[i] = (1.0 - x) * b[i] + x * b[i + 1];
>         }
>       }
>       const double v = (1.0 - x) * b[0] + x * b[1];
>       const double slope = n * (b[1] - b[0]);
>       if (v == 0.0) {
>         return x;
>       }
>       ((v < 0.0) == rising ? lo : hi) = x;
>       double next = slope != 0.0 ? x - v / slope : 0.5 * (lo + hi);
>       if (!(next > lo && next < hi)) {
>         next = 0.5 * (lo + hi);
>       }
>       if (std::fabs(next - x) <= 0x1p-52 || hi - lo <= 0x1p-52) {
>         return next;
>       }
>       x = next;
>     }
>     return x;
>   }
>
>   void one_root(const Interval* c, int n, double t0, double t1, bool rising, double bound) {
>     double mid[kMaxPoly + 1];
>     for (int i = 0; i <= n; ++i) {
>       mid[i] = c[i].mid();
>     }
>     const double s = locate(mid, n, rising);
>     const auto before = [&](const Interval& v) { return rising ? v.hi() < 0.0 : v.lo() > 0.0; };
>     const auto after = [&](const Interval& v) { return rising ? v.lo() > 0.0 : v.hi() < 0.0; };
>     // The smallest step to either side at which the sign is certain. The root is between them.
>     double a = 0.0;
>     double b = 1.0;
>     bool a_sure = before(c[0]);
>     bool b_sure = after(c[n]);
>     bool a_done = false;
>     bool b_done = false;
>     for (double step = 0x1p-50; step < 1.0 && !(a_done && b_done); step *= 16.0) {
>       if (!a_done) {
>         const double x = s - step;
>         if (!(x > 0.0)) {
>           a_done = true;
>         } else if (before(value(c, n, x))) {
>           a = x;
>           a_sure = a_done = true;
>         }
>       }
>       if (!b_done) {
>         const double x = s + step;
>         if (!(x < 1.0)) {
>           b_done = true;
>         } else if (after(value(c, n, x))) {
>           b = x;
>           b_sure = b_done = true;
>         }
>       }
>     }
>     const Interval width(t1 - t0);
>     Zero z;
>     z.lo = std::clamp((Interval(t0) + Interval(a) * width).lo(), t0, t1);
>     z.hi = std::clamp((Interval(t0) + Interval(b) * width).hi(), t0, t1);
>     z.simple = a_sure && b_sure;
>     z.bound = bound;
>     out_.push_back(z);
>   }
>
>   std::vector<Zero>& out_;
>   int budget_ = kBudget;
> };
>
> void isolate(const Interval* c, int n, std::vector<Zero>& out) {
>   out.clear();
>   Isolator(out).solve(c, n, 0.0, 1.0);
> }
>
> // The polynomial that is zero where the distance from p to the piece stops changing. With D the
> // control points minus p times their weights, and W the weights: the squared distance is
> // D.D / W^2, and its slope is 2 n h / W^3 with h = W (D.E) - V (D.D), where E and V are the steps
> // between neighbouring control points of D and of W. Returns the degree of h.
> int stationary(const Piece& piece, const IVec3* xyz, const Interval* w, const IVec3& p,
>                const IVec3* d, Interval* h) {
>   const int n = static_cast<int>(piece.degree);
>   IVec3 step[kTop];
>   if (!piece.rational) {
>     for (int i = 0; i < n; ++i) {
>       step[i] = xyz[i + 1] - xyz[i];
>     }
>     multiply(d, n, step, n - 1, h);
>     return 2 * n - 1;
>   }
>   Interval weight_step[kTop];
>   for (int i = 0; i < n; ++i) {
>     weight_step[i] = w[i + 1] - w[i];
>     step[i] = (xyz[i + 1] - xyz[i]) - weight_step[i] * p;
>   }
>   Interval along[2 * kTop];
>   Interval squared[2 * kTop + 1];
>   Interval first[kMaxPoly + 1];
>   Interval second[kMaxPoly + 1];
>   multiply(d, n, step, n - 1, along);
>   multiply(d, n, d, n, squared);
>   multiply(w, n, along, 2 * n - 1, first);
>   multiply(weight_step, n - 1, squared, 2 * n, second);
>   for (int k = 0; k <= 3 * n - 1; ++k) {
>     h[k] = first[k] - second[k];
>   }
>   return 3 * n - 1;
> }
>
> IVec3 hull_of(const IVec3* c, int n) {
>   IVec3 out = c[0];
>   for (int i = 1; i <= n; ++i) {
>     out = hull(out, c[i]);
>   }
>   return out;
> }
> Interval hull_of(const Interval* c, int n) {
>   Interval out = c[0];
>   for (int i = 1; i <= n; ++i) {
>     out = hull(out, c[i]);
>   }
>   return out;
> }
>
> // The way a piece runs between t0 and t1: its derivative there, up to a positive factor.
> IVec3 way_at(const PieceCurve& c, const Piece& piece, double t0, double t1) {
>   const int n = static_cast<int>(piece.degree);
>   const IVec3* xyz = &c.xyz[piece.first];
>   const Interval* w = &c.w[piece.first];
>   IVec3 step[kTop + 1];
>   IVec3 part[kTop + 1];
>   for (int i = 0; i < n; ++i) {
>     step[i] = xyz[i + 1] - xyz[i];
>   }
>   restricted(step, n - 1, t0, t1, part);
>   const IVec3 along = hull_of(part, n - 1);
>   if (!piece.rational) {
>     return along;
>   }
>   // (X / W)' = (X' W - X W') / W^2
>   Interval weight_step[kTop + 1];
>   Interval weight_part[kTop + 1];
>   for (int i = 0; i < n; ++i) {
>     weight_step[i] = w[i + 1] - w[i];
>   }
>   restricted(weight_step, n - 1, t0, t1, weight_part);
>   const Interval weight_along = hull_of(weight_part, n - 1);
>   restricted(xyz, n, t0, t1, part);
>   restricted(w, n, t0, t1, weight_part);
>   return hull_of(weight_part, n) * along - weight_along * hull_of(part, n);
> }
>
> void add_box(PieceCurve& out, Piece& piece) {
>   IVec3 all;
>   for (std::uint32_t j = 0; j <= piece.degree; ++j) {
>     const IVec3 point = divide(out.xyz[piece.first + j], out.w[piece.first + j]);
>     all = j == 0 ? point : hull(all, point);
>   }
>   piece.box = all.box();
>   out.box = out.pieces.empty() ? piece.box : hull(out.box, piece.box);
> }
>
> // Why a B-spline curve's numbers describe no curve that is evaluated, or nullptr.
> const char* refuse(const BSplineCurve& c, bool any_degree = false) {
>   const std::size_t n = c.points.size();
>   if (c.degree < 1) {
>     return "is a B-spline curve of degree 0";
>   }
>   if (c.degree > kMaxCurveDegree && !any_degree) {
>     return "is a B-spline curve of a degree above 16, the highest that is evaluated";
>   }
>   if (n <= c.degree || c.knots.size() != n + c.degree + 1) {
>     return "is a B-spline curve whose knots do not fit its points";
>   }
>   if (!c.weights.empty() && c.weights.size() != n) {
>     return "is a B-spline curve whose weights do not fit its points";
>   }
>   for (const Vec3& p : c.points) {
>     if (!is_finite(p)) {
>       return "is a B-spline curve with a value that is not a finite number";
>     }
>   }
>   for (const double w : c.weights) {
>     if (!std::isfinite(w)) {
>       return "is a B-spline curve with a value that is not a finite number";
>     }
>     if (!(w > 0.0)) {
>       return "is a B-spline curve with a weight that is not positive";
>     }
>   }
>   for (std::size_t i = 0; i < c.knots.size(); ++i) {
>     if (!std::isfinite(c.knots[i])) {
>       return "is a B-spline curve with a value that is not a finite number";
>     }
>     if (i > 0 && c.knots[i] < c.knots[i - 1]) {
>       return "is a B-spline curve whose knots decrease";
>     }
>   }
>   return nullptr;
> }
>
> // Appends the part of a curve, whose numbers were checked, from t0 up to t1. One piece for each
> // stretch between two knots. Its control points are values of the curve's blossom: the curve's
> // own recurrence (de Boor), run with the start of the piece for some of its steps and the end
> // of the piece for the others. Returns the reason when the part is not one curve.
> const char* append(const BSplineCurve& c, double t0, double t1, PieceCurve& out) {
>   const std::size_t n = c.points.size();
>   const std::uint32_t p = c.degree;
>   t0 = std::max(t0, c.knots[p]);
>   t1 = std::min(t1, c.knots[n]);
>   if (!(t0 < t1)) {
>     return "has no length on its curve";
>   }
>   // A knot strictly inside that counts more than `degree` times cuts the curve in two.
>   for (std::size_t i = 0; i + p < c.knots.size(); ++i) {
>     if (c.knots[i] == c.knots[i + p] && c.knots[i] > t0 && c.knots[i] < t1) {
>       return "is a B-spline curve that is not in one piece";
>     }
>   }
>   const bool rational = !c.weights.empty();
>   for (std::size_t k = p; k < n; ++k) {
>     const double a = std::max(c.knots[k], t0);
>     const double b = std::min(c.knots[k + 1], t1);
>     if (!(a < b)) {
>       continue;
>     }
>     Piece piece;
>     piece.first = static_cast<std::uint32_t>(out.xyz.size());
>     piece.degree = p;
>     piece.rational = rational;
>     for (std::uint32_t j = 0; j <= p; ++j) {
>       IVec3 x[kTop + 1];
>       Interval w[kTop + 1];
>       for (std::uint32_t i = 0; i <= p; ++i) {
>         const std::size_t at = k - p + i;
>         w[i] = Interval(rational ? c.weights[at] : 1.0);
>         x[i] = w[i] * IVec3(c.points[at]);
>       }
>       for (std::uint32_t r = 1; r <= p; ++r) {
>         const Interval t(r <= p - j ? a : b);
>         for (std::uint32_t i = p; i >= r; --i) {
>           const std::size_t at = k - p + i;
>           const Interval from(c.knots[at]);
>           const Interval share = (t - from) / (Interval(c.knots[at + p - r + 1]) - from);
>           const Interval rest = Interval(1.0) - share;
>           x[i] = rest * x[i - 1] + share * x[i];
>           if (rational) {
>             w[i] = rest * w[i - 1] + share * w[i];
>           }
>         }
>       }
>       out.xyz.push_back(x[p]);
>       out.w.push_back(rational ? w[p] : Interval(1.0));
>     }
>     add_box(out, piece);
>     out.pieces.push_back(piece);
>   }
>   return nullptr;
> }
>
> // Puts everything back as it was before a stretch was started.
> struct Undo {
>   PieceCurve& out;
>   std::size_t points;
>   std::size_t pieces;
>   Box3 box;
>   explicit Undo(PieceCurve& o)
>       : out(o), points(o.xyz.size()), pieces(o.pieces.size()), box(o.box) {}
>   const char* operator()(const char* why) const {
>     out.xyz.resize(points);
>     out.w.resize(points);
>     out.pieces.resize(pieces);
>     out.box = box;
>     return why;
>   }
> };
>
> // A piece of degree 2 from its three control points in the frame's own coordinates.
> void add_conic(const Frame3& f, const Interval* x, const Interval* y, const Interval* w,
>                bool rational, PieceCurve& out) {
>   Piece piece;
>   piece.first = static_cast<std::uint32_t>(out.xyz.size());
>   piece.degree = 2;
>   piece.rational = rational;
>   for (int i = 0; i < 3; ++i) {
>     out.xyz.push_back(w[i] * IVec3(f.origin) + x[i] * IVec3(f.x) + y[i] * IVec3(f.y));
>     out.w.push_back(w[i]);
>   }
>   add_box(out, piece);
>   out.pieces.push_back(piece);
> }
>
> }  // namespace
>
> const char* add_spline(const BSplineCurve& c, double t0, double t1, PieceCurve& out) {
>   if (const char* why = refuse(c)) {
>     return why;
>   }
>   if (!std::isfinite(t0) || !std::isfinite(t1)) {
>     return "has no length on its curve";
>   }
>   const Undo undo(out);
>   if (const char* why = append(c, t0, t1, out)) {
>     return undo(why);
>   }
>   return nullptr;
> }
>
> // With s = tanh(u / 2): cosh u = (1 + s^2) / (1 - s^2) and sinh u = 2 s / (1 - s^2). So the
> // curve is the quotient of two polynomials of degree 2 in s, and one piece holds any stretch.
> const char* add_hyperbola(const Frame3& f, double a, double b, double s0, double s1,
>                           PieceCurve& out) {
>   if (!(a > 0.0 && b > 0.0 && std::isfinite(a) && std::isfinite(b))) {
>     return "is a hyperbola with an axis that is not a positive number";
>   }
>   if (!(s0 < s1)) {
>     return "has no length on its curve";
>   }
>   // Towards s = 1 the curve runs off to infinity: there it is no edge of a part.
>   if (!(s0 > -1.0 + 1e-6 && s1 < 1.0 - 1e-6)) {
>     return "reaches too far out on its hyperbola";
>   }
>   const Interval p(s0);
>   const Interval q(s1);
>   const Interval one(1.0);
>   const Interval ia(a);
>   const Interval ib(b);
>   const Interval x[3] = {ia * (one + sqr(p)), ia * (one + p * q), ia * (one + sqr(q))};
>   const Interval y[3] = {Interval(2.0) * ib * p, ib * (p + q), Interval(2.0) * ib * q};
>   const Interval w[3] = {one - sqr(p), one - p * q, one - sqr(q)};
>   add_conic(f, x, y, w, true, out);
>   return nullptr;
> }
>
> const char* add_parabola(const Frame3& f, double focal, double u0, double u1, PieceCurve& out) {
>   if (!(focal > 0.0 && std::isfinite(focal))) {
>     return "is a parabola with a focal distance that is not a positive number";
>   }
>   if (!(u0 < u1) || !std::isfinite(u0) || !std::isfinite(u1)) {
>     return "has no length on its curve";
>   }
>   const Interval p(u0);
>   const Interval q(u1);
>   const Interval k(focal);
>   const Interval x[3] = {k * sqr(p), k * p * q, k * sqr(q)};
>   const Interval y[3] = {Interval(2.0) * k * p, k * (p + q), Interval(2.0) * k * q};
>   const Interval w[3] = {Interval(1.0), Interval(1.0), Interval(1.0)};
>   add_conic(f, x, y, w, false, out);
>   return nullptr;
> }
>
> // The part of the unit circle between the unit vectors p and q, less than half a turn apart, is
> // the quotient with the middle control point (p + q) / 2c and the weights 1, c, 1, where c is the
> // cosine of half the angle between them.
> const char* add_ellipse(const Stretch& st, PieceCurve& out) {
>   if (!(st.a > 0.0 && st.b > 0.0 && std::isfinite(st.a) && std::isfinite(st.b))) {
>     return "is an ellipse with an axis that is not a positive number";
>   }
>   struct Way {
>     Interval c, s;
>   };
>   const auto unit = [](const Interval& c, const Interval& s) {
>     const Interval len = sqrt(sqr(c) + sqr(s));
>     return Way{c / len, s / len};
>   };
>   const auto quarter_on = [](const Way& a) { return Way{-a.s, a.c}; };
>   // The way halfway between two that are less than half a turn apart. When they are almost
>   // opposite, a quarter turn on from the first: that lies between them as well.
>   const auto between = [&](const Way& a, const Way& b) {
>     const Interval c = a.c + b.c;
>     const Interval s = a.s + b.s;
>     return (sqr(c) + sqr(s)).lo() > 1e-6 ? unit(c, s) : quarter_on(a);
>   };
>   // The ways where the pieces meet, at most a quarter turn apart, give or take the rounding. Which
>   // of the cases it is comes from the stretch itself, so no angle is ever compared with a limit.
>   const Way first = unit(Interval(st.d0.c), Interval(st.d0.s));
>   const Way last = unit(Interval(st.d1.c), Interval(st.d1.s));
>   Way at[5];
>   int count = 0;
>   at[count++] = first;
>   switch (st.sweep) {
>     case Sweep::Full:
>       at[count++] = quarter_on(at[0]);
>       at[count++] = quarter_on(at[1]);
>       at[count++] = quarter_on(at[2]);
>       at[count++] = first;
>       break;
>     case Sweep::Half:
>       at[count++] = quarter_on(first);
>       at[count++] = last;
>       break;
>     case Sweep::Minor:
>       at[count++] = between(first, last);
>       at[count++] = last;
>       break;
>     case Sweep::Major: {
>       // The middle of the long way round is opposite the middle of the short one.
>       const Interval c = -(first.c + last.c);
>       const Interval s = -(first.s + last.s);
>       const Way middle = (sqr(c) + sqr(s)).lo() > 1e-6 ? unit(c, s) : quarter_on(first);
>       at[count++] = between(first, middle);
>       at[count++] = middle;
>       at[count++] = between(middle, last);
>       at[count++] = last;
>       break;
>     }
>   }
>   const Interval half(0.5);
>   const Interval one(1.0);
>   const Interval a(st.a);
>   const Interval b(st.b);
>   const Undo undo(out);
>   for (int i = 0; i + 1 < count; ++i) {
>     const Way& p = at[i];
>     const Way& q = at[i + 1];
>     const Interval c = sqrt(half * (one + p.c * q.c + p.s * q.s));
>     if (!(c.lo() > 0.25)) {  // more than five twelfths of a turn: the numbers are no stretch
>       return undo("is an ellipse whose ends could not be read");
>     }
>     const Interval x[3] = {a * p.c, a * (half * (p.c + q.c) / c), a * q.c};
>     const Interval y[3] = {b * p.s, b * (half * (p.s + q.s) / c), b * q.s};
>     const Interval w[3] = {one, c, one};
>     add_conic(st.frame, x, y, w, true, out);
>   }
>   return nullptr;
> }
>
> const char* pieces_of(const Model& m, const Edge& e, PieceCurve& out) {
>   if (e.curve >= m.curves.size()) {
>     return "has no curve";
>   }
>   if (!std::isfinite(e.t0) || !std::isfinite(e.t1)) {
>     return "has no length on its curve";
>   }
>   const Curve& c = m.curves[e.curve];
>   const double from = std::min(e.t0, e.t1);
>   const double to = std::max(e.t0, e.t1);
>   switch (c.kind) {
>     case CurveKind::Hyperbola:
>       return add_hyperbola(c.frame, c.params[0], c.params[1], from, to, out);
>     case CurveKind::Parabola:
>       return add_parabola(c.frame, c.params[0], from, to, out);
>     case CurveKind::BSpline:
>       break;
>     default:
>       return "has no curve that could be read, or one of a kind that is not evaluated";
>   }
>   if (c.spline >= m.splines.size()) {
>     return "is a B-spline curve whose numbers could not be read";
>   }
>   const BSplineCurve& s = m.splines[c.spline];
>   if (const char* why = refuse(s)) {
>     return why;
>   }
>   const double lo = s.knots[s.degree];
>   const double hi = s.knots[s.points.size()];
>   const Undo undo(out);
>   if (to > hi || from < lo) {
>     // The edge passes the place where a closed curve starts: up to the curve's end, and on from
>     // its start. A part of no length is left out.
>     if (to > hi && from < lo) {
>       return "has no length on its curve";
>     }
>     const double a = to > hi ? from : from + (hi - lo);
>     const double b = to > hi ? to - (hi - lo) : to;
>     if (a < hi) {
>       if (const char* why = append(s, a, hi, out)) {
>         return undo(why);
>       }
>     }
>     if (lo < b) {
>       if (const char* why = append(s, lo, b, out)) {
>         return undo(why);
>       }
>     }
>     return out.pieces.size() > undo.pieces ? nullptr : undo("has no length on its curve");
>   }
>   if (const char* why = append(s, from, to, out)) {
>     return undo(why);
>   }
>   return nullptr;
> }
>
> bool inside_its_points(const BSplineCurve& c) { return refuse(c, true) == nullptr; }
>
> IVec3 point_at(const PieceCurve& c, std::uint32_t index, const Interval& t) {
>   const Piece& piece = c.pieces[index];
>   const int n = static_cast<int>(piece.degree);
>   const double t0 = std::clamp(t.lo(), 0.0, 1.0);
>   const double t1 = std::clamp(t.hi(), 0.0, 1.0);
>   IVec3 part[kTop + 1];
>   Interval weight[kTop + 1];
>   if (t0 == t1) {
>     // One place: de Casteljau's steps.
>     const Interval at(t0);
>     const Interval rest = Interval(1.0) - at;
>     std::copy(&c.xyz[piece.first], &c.xyz[piece.first] + n + 1, part);
>     std::copy(&c.w[piece.first], &c.w[piece.first] + n + 1, weight);
>     for (int r = 1; r <= n; ++r) {
>       for (int i = 0; i + r <= n; ++i) {
>         part[i] = rest * part[i] + at * part[i + 1];
>         if (piece.rational) {
>           weight[i] = rest * weight[i] + at * weight[i + 1];
>         }
>       }
>     }
>     return piece.rational ? divide(part[0], weight[0]) : part[0];
>   }
>   // A stretch: it lies inside the hull of its own control points.
>   restricted(&c.xyz[piece.first], n, t0, t1, part);
>   if (!piece.rational) {
>     return hull_of(part, n);
>   }
>   restricted(&c.w[piece.first], n, t0, t1, weight);
>   IVec3 out = divide(part[0], weight[0]);
>   for (int i = 1; i <= n; ++i) {
>     out = hull(out, divide(part[i], weight[i]));
>   }
>   return out;
> }
>
> // How far off a segment is: the distance to it is a convex function, so no point of the part is
> // farther from it than a control point. And every point of the segment is the foot of one of the
> // part's points, because the part runs from one end to the other.
> //
> // How far off an arc of radius R is: with e = |P - centre|^2 - R^2 and h the height over the
> // arc's plane, the distance from P to the axis is the root of R^2 + e - h^2. Both e and h are
> // quotients of polynomials in Bernstein form. The part and the arc cover each other because the
> // part never turns back: it runs within 45 degrees of the chord and the arc within 30, which
> // leaves less than a right angle between the two.
> ShortArc short_arc(const PieceCurve& c, std::uint32_t index, double t0, double t1, double enough) {
>   const Piece& piece = c.pieces[index];
>   const int n = static_cast<int>(piece.degree);
>   IVec3 x[kTop + 1];
>   Interval w[kTop + 1];
>   restricted(&c.xyz[piece.first], n, t0, t1, x);
>   restricted(&c.w[piece.first], n, t0, t1, w);
>   ShortArc o;
>   o.off = kInf;
>   IVec3 all = divide(x[0], w[0]);
>   for (int i = 1; i <= n; ++i) {
>     all = hull(all, divide(x[i], w[i]));
>   }
>   o.box = all.box();
>   o.from = divide(x[0], w[0]).mid();
>   o.to = divide(x[n], w[n]).mid();
>   const Vec3 chord = o.to - o.from;
>   const double len = norm(chord);
>   const double least = hull_of(w, n).lo();
>   if (!(len > 1e-9) || !std::isfinite(len) || !(least > 0.0)) {
>     return o;
>   }
>   // From here on relative to `from`, times the weight.
>   IVec3 step[kTop + 1];
>   Interval weight_step[kTop + 1];
>   for (int i = 0; i <= n; ++i) {
>     x[i] = x[i] - w[i] * IVec3(o.from);
>   }
>   for (int i = 0; i < n; ++i) {
>     step[i] = x[i + 1] - x[i];
>     weight_step[i] = w[i + 1] - w[i];
>   }
>   const IVec3 way =
>       hull_of(w, n) * hull_of(step, n - 1) - hull_of(weight_step, n - 1) * hull_of(x, n);
>   const IVec3 u(chord / len);
>   const double ahead = dot(way, u).lo();
>   o.turn = ahead > 0.0 ? norm(cross(way, u)).hi() / ahead : kInf;  // the tangent: never too small
>   if (!(o.turn <= 1.0)) {
>     return o;
>   }
>   double off = 0.0;
>   for (int i = 0; i <= n; ++i) {
>     const IVec3 at = divide(x[i], w[i]);
>     const double s = std::clamp(dot(at.mid(), chord) / len, 0.0, len);
>     off = std::max(off, norm(at - Interval(s) * u).hi());
>   }
>   if (off <= enough) {
>     o.off = off;
>     return o;
>   }
>   // The circle through the two ends and the middle.
>   IVec3 left[kTop + 1];
>   IVec3 right[kTop + 1];
>   Interval weight_left[kTop + 1];
>   Interval weight_right[kTop + 1];
>   split<IVec3, kTop + 1>(x, n, Interval(0.5), left, right);
>   split<Interval, kTop + 1>(w, n, Interval(0.5), weight_left, weight_right);
>   const Vec3 middle = divide(left[n], weight_left[n]).mid();
>   const Vec3 up = cross(middle, chord);
>   const double size = norm(up);
>   if (!(size > 0.0)) {
>     return o;
>   }
>   const Vec3 centre = (dot(middle, middle) * cross(chord, up) + len * len * cross(up, middle)) /
>                       (2.0 * size * size);
>   o.axis = up / size;
>   o.centre = o.from + centre;
>   o.radius = norm(centre);
>   if (!(o.radius >= len) || !std::isfinite(o.radius)) {
>     return o;
>   }
>   Interval square[kMaxPoly + 1];
>   Interval weights[kMaxPoly + 1];
>   double h = 0.0;
>   for (int i = 0; i <= n; ++i) {
>     x[i] = x[i] - w[i] * IVec3(centre);
>     h = std::max(h, abs(dot(x[i], IVec3(o.axis))).hi() / least);
>   }
>   multiply(x, n, x, n, square);
>   multiply(w, n, w, n, weights);
>   double e = 0.0;
>   for (int k = 0; k <= 2 * n; ++k) {
>     e = std::max(e, abs(square[k] - sqr(Interval(o.radius)) * weights[k]).hi() / (least * least));
>   }
>   const double across =
>       (e + h * h) / (o.radius + std::sqrt(std::max(0.0, o.radius * o.radius - e - h * h)));
>   o.off = hypot2(across, h) * (1.0 + 1e-9) + 1e-15 * (norm(o.centre) + o.radius);
>   return o;
> }
>
> IVec3 start_of(const PieceCurve& c) {
>   const Piece& piece = c.pieces.front();
>   return divide(c.xyz[piece.first], c.w[piece.first]);
> }
>
> IVec3 end_of(const PieceCurve& c) {
>   const Piece& piece = c.pieces.back();
>   return divide(c.xyz[piece.first + piece.degree], c.w[piece.first + piece.degree]);
> }
>
> // At an end a piece runs towards its next control point, and when that one is in the same
> // place, towards the one after.
> Vec3 travel_at(const PieceCurve& c, bool at_end) {
>   if (c.pieces.empty()) {
>     return {};
>   }
>   const Piece& piece = at_end ? c.pieces.back() : c.pieces.front();
>   const auto point = [&](std::uint32_t j) {
>     return divide(c.xyz[piece.first + j], c.w[piece.first + j]).mid();
>   };
>   const Vec3 size = piece.box.hi - piece.box.lo;
>   const double least = 1e-9 * (norm(size) + std::numeric_limits<double>::min());
>   const Vec3 corner = point(at_end ? piece.degree : 0);
>   for (std::uint32_t j = 1; j <= piece.degree; ++j) {
>     const Vec3 other = point(at_end ? piece.degree - j : j);
>     const Vec3 way = at_end ? corner - other : other - corner;
>     if (const double len = norm(way); len > least && std::isfinite(len)) {
>       return way / len;
>     }
>   }
>   return {};
> }
>
> Nearest nearest_on(const PieceCurve& c, const Vec3& p, PieceTangent* tangent) {
>   Nearest out;
>   if (tangent != nullptr) {
>     *tangent = PieceTangent{};
>   }
>   if (c.pieces.empty()) {
>     out.distance = Interval(0.0, kInf);
>     out.where = kInside | kStart | kEnd;
>     return out;
>   }
>   // Every place that may be the nearest: the two ends, the joints, and where the distance
>   // stops changing along a piece.
>   enum : std::uint8_t { kAtStart, kAtEnd, kAtJoint, kAtRoot, kAtOther };
>   struct Seen {
>     Interval distance;
>     IVec3 point;
>     std::uint32_t piece = 0;
>     double lo = 0.0;
>     double hi = 0.0;
>     std::uint8_t kind = kAtOther;
>   };
>   thread_local std::vector<Seen> seen;
>   thread_local std::vector<Zero> zeros;
>   seen.clear();
>   const IVec3 ip(p);
>   const auto count = static_cast<std::uint32_t>(c.pieces.size());
>   const IVec3 start = start_of(c);
>   const IVec3 end = end_of(c);
>   seen.push_back({norm(ip - start), start, 0, 0.0, 0.0, kAtStart});
>   seen.push_back({norm(ip - end), end, count - 1, 1.0, 1.0, kAtEnd});
>   double hi = std::min(seen[0].distance.hi(), seen[1].distance.hi());
>   for (std::uint32_t index = 0; index < count; ++index) {
>     const Piece& piece = c.pieces[index];
>     // A piece whose box is farther than a point already found cannot hold the nearest one.
>     if (box_lower(piece.box, p) > hi) {
>       continue;
>     }
>     const int n = static_cast<int>(piece.degree);
>     const IVec3* xyz = &c.xyz[piece.first];
>     const Interval* w = &c.w[piece.first];
>     IVec3 d[kTop + 1];
>     double least_weight = 1.0;
>     for (int j = 0; j <= n; ++j) {
>       d[j] = piece.rational ? xyz[j] - w[j] * ip : xyz[j] - ip;
>       least_weight = std::min(least_weight, w[j].lo());
>     }
>     const Interval at_start = piece.rational ? sqr_norm(d[0]) / sqr(w[0]) : sqr_norm(d[0]);
>     if (index > 0) {
>       const Interval distance = sqrt(at_start);
>       seen.push_back({distance, divide(xyz[0], w[0]), index, 0.0, 0.0, kAtJoint});
>       hi = std::min(hi, distance.hi());
>     }
>     Interval h[kMaxPoly + 1];
>     const int degree = stationary(piece, xyz, w, ip, d, h);
>     // The slope of the squared distance is 2 n h / W^3, and W is nowhere below its least
>     // control value.
>     const Interval steep =
>         Interval(2.0 * n) / (Interval(least_weight) * sqr(Interval(least_weight)));
>     double size = 0.0;
>     for (int k = 0; k <= degree; ++k) {
>       size = std::max({size, std::fabs(h[k].lo()), std::fabs(h[k].hi())});
>     }
>     if (size < kInf && (steep * Interval(size)).hi() <= 1e-13 * at_start.lo()) {
>       // Along the whole piece the distance hardly changes: p sits where every point of it is as
>       // near, as on the axis of a circular arc. The piece is one place.
>       zeros.assign(1, Zero{0.0, 1.0, false, size});
>     } else {
>       isolate(h, degree, zeros);
>     }
>     for (const Zero& z : zeros) {
>       Seen place;
>       place.piece = index;
>       place.lo = z.lo;
>       place.hi = z.hi;
>       place.kind = z.simple ? kAtRoot : kAtOther;
>       place.point = point_at(c, index, Interval(z.lo, z.hi));
>       place.distance = norm(ip - place.point);
>       if (z.hi - z.lo > 1e-9) {
>         // A wide place. Its middle is a point of the curve, which gives the upper end. For the
>         // lower end the squared distance is followed from the middle with its steepest slope,
>         // which is small where roots run together.
>         const IVec3 middle = point_at(c, index, Interval(0.5 * (z.lo + z.hi)));
>         const Interval at_middle = sqr_norm(ip - middle);
>         double lower = place.distance.lo();
>         if (z.bound < kInf) {
>           const Interval drop =
>               steep * Interval(z.bound) * (Interval(z.hi) - Interval(z.lo)) * Interval(0.5);
>           lower = std::max(lower, sqrt(max(at_middle - drop, Interval(0.0))).lo());
>         }
>         const double upper = sqrt(at_middle).hi();
>         place.point = middle;
>         place.distance = Interval(std::min(lower, upper), upper);
>       }
>       hi = std::min(hi, place.distance.hi());
>       seen.push_back(place);
>     }
>   }
>   std::size_t best = 0;
>   double lo = kInf;
>   for (std::size_t k = 0; k < seen.size(); ++k) {
>     lo = std::min(lo, seen[k].distance.lo());
>     if (seen[k].distance.hi() < seen[best].distance.hi()) {
>       best = k;
>     }
>   }
>   hi = seen[best].distance.hi();
>   bool only = seen[best].kind == kAtRoot;
>   for (std::size_t k = 0; k < seen.size(); ++k) {
>     if (seen[k].distance.lo() <= hi) {
>       out.where |= seen[k].kind == kAtStart ? kStart : (seen[k].kind == kAtEnd ? kEnd : kInside);
>       only = only && k == best;
>     }
>   }
>   out.point = seen[best].point;
>   out.distance = Interval(std::min(lo, hi), hi);
>   if (tangent != nullptr && only) {
>     tangent->way = way_at(c, c.pieces[seen[best].piece], seen[best].lo, seen[best].hi);
>     tangent->only = true;
>   }
>   return out;
> }
>
> void crossings(const PieceCurve& c, const IVec3& a, const IVec3& m, std::vector<Crossing>& out) {
>   out.clear();
>   thread_local std::vector<Zero> zeros;
>   const auto count = static_cast<std::uint32_t>(c.pieces.size());
>   for (std::uint32_t index = 0; index < count; ++index) {
>     const Piece& piece = c.pieces[index];
>     // A piece whose box is clear of the plane does not meet it.
>     const Interval side = dot(IVec3(piece.box) - a, m);
>     if (side.lo() > 0.0 || side.hi() < 0.0) {
>       continue;
>     }
>     // The height above the plane, times the weight, is a polynomial of the piece's degree.
>     const int n = static_cast<int>(piece.degree);
>     Interval height[kTop + 1];
>     for (int j = 0; j <= n; ++j) {
>       const IVec3& x = c.xyz[piece.first + static_cast<std::uint32_t>(j)];
>       const Interval& w = c.w[piece.first + static_cast<std::uint32_t>(j)];
>       height[j] = dot(piece.rational ? x - w * a : x - a, m);
>     }
>     isolate(height, n, zeros);
>     for (const Zero& z : zeros) {
>       out.push_back({point_at(c, index, Interval(z.lo, z.hi)), z.simple, index});
>     }
>   }
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[E2 a hyperbola is one rational piece of degree 2 in s = tanh(u  2), a parabola one polynomial piece of degree 2; only add, subtract, multiply, divide and square root]] - `rationale_for` [INFERRED]
- [[E3 a B-spline curve is evaluated up to degree 16; above it, or with a weight that is not positive, a decreasing knot or missing data, the edge is refused with its own reason]] - `rationale_for` [INFERRED]
- [[Isolator]] - `contains` [EXTRACTED]
- [[Pascal]] - `contains` [EXTRACTED]
- [[Undo]] - `contains` [EXTRACTED]
- [[Zero]] - `contains` [EXTRACTED]
- [[add_box()]] - `contains` [EXTRACTED]
- [[add_conic()]] - `contains` [EXTRACTED]
- [[add_ellipse()]] - `contains` [EXTRACTED]
- [[add_hyperbola()]] - `contains` [EXTRACTED]
- [[add_parabola()]] - `contains` [EXTRACTED]
- [[add_spline()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[append()]] - `contains` [EXTRACTED]
- [[bezier.h]] - `imports` [EXTRACTED]
- [[box_lower()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[crossings()_2]] - `contains` [EXTRACTED]
- [[divide()]] - `contains` [EXTRACTED]
- [[end_of()_2]] - `contains` [EXTRACTED]
- [[hull_of()]] - `contains` [EXTRACTED]
- [[inside_its_points()]] - `contains` [EXTRACTED]
- [[isolate()]] - `contains` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[multiply()]] - `contains` [EXTRACTED]
- [[nearest_on()_2]] - `contains` [EXTRACTED]
- [[pieces_of()]] - `contains` [EXTRACTED]
- [[point_at()_4]] - `contains` [EXTRACTED]
- [[refuse()_2]] - `contains` [EXTRACTED]
- [[restricted()]] - `contains` [EXTRACTED]
- [[short_arc()]] - `contains` [EXTRACTED]
- [[sign_of()_1]] - `contains` [EXTRACTED]
- [[split()]] - `contains` [EXTRACTED]
- [[start_of()_1]] - `contains` [EXTRACTED]
- [[stationary()]] - `contains` [EXTRACTED]
- [[travel_at()]] - `contains` [EXTRACTED]
- [[value()_1]] - `contains` [EXTRACTED]
- [[way_at()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6