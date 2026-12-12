---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 116"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# patch.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/patch.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp) · 926 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-08 · `f60007bb9` · Freeform faces: no side from a normal that is only rounding
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Patches: making them from the model's surfaces, and the nearest point of a face made of them.
// The boundary of a face in the plane of its surface's parameters is in patch_trim.cpp.
//
// The proof that a part of a patch has one low point. Let X(u, v) and w(u, v) be the part's
// numerator and weight, p the point and r a distance. With
//
//     h = |X - p w|^2 - (r w)^2
//
// is positive exactly where the surface is farther from p than r. It is a polynomial of twice the
// degrees, and its control values come from those of X and w. Every polynomial lies between the
// smallest and the largest of its control values. The second derivatives of h have the second
// differences of its control values as theirs, so those show whether h is convex on the part. A
// convex h lies above its tangent plane at any place, and at the low point that plane is flat.
//
// The squared distance is |X - p w|^2 / w^2, which is no smaller than the smallest quotient of
// their control values. On a part of a sphere around p all of those are the same: this is the bound
// that counts where h is not convex.
//
// Let r be the distance at the lowest place. Going straight from there to any other place, x from 0
// to 1, h starts at 0 and bends upwards, so h' >= h / x. The squared distance is r^2 + h / w^2. It
// stops rising only where h' = 2 h w' / w, which needs x w' / w >= 1/2. So where the weight changes
// by less than that, no other place of the part is low, not even one on its sides. A face that
// does not contain the one low place therefore has its nearest point on its boundary.
//
// Numbers are rounded here as they come, unlike in kernel.cpp. Every formula is a short chain of
// weighted means and dot products, so a fixed allowance (`err` below) covers their rounding. It is
// about ten times what counting the operations gives.
```

> [!abstract]- Full source (926 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Patches: making them from the model's surfaces, and the nearest point of a face made of them.
> // The boundary of a face in the plane of its surface's parameters is in patch_trim.cpp.
> //
> // The proof that a part of a patch has one low point. Let X(u, v) and w(u, v) be the part's
> // numerator and weight, p the point and r a distance. With
> //
> //     h = |X - p w|^2 - (r w)^2
> //
> // is positive exactly where the surface is farther from p than r. It is a polynomial of twice the
> // degrees, and its control values come from those of X and w. Every polynomial lies between the
> // smallest and the largest of its control values. The second derivatives of h have the second
> // differences of its control values as theirs, so those show whether h is convex on the part. A
> // convex h lies above its tangent plane at any place, and at the low point that plane is flat.
> //
> // The squared distance is |X - p w|^2 / w^2, which is no smaller than the smallest quotient of
> // their control values. On a part of a sphere around p all of those are the same: this is the bound
> // that counts where h is not convex.
> //
> // Let r be the distance at the lowest place. Going straight from there to any other place, x from 0
> // to 1, h starts at 0 and bends upwards, so h' >= h / x. The squared distance is r^2 + h / w^2. It
> // stops rising only where h' = 2 h w' / w, which needs x w' / w >= 1/2. So where the weight changes
> // by less than that, no other place of the part is low, not even one on its sides. A face that
> // does not contain the one low place therefore has its nearest point on its boundary.
> //
> // Numbers are rounded here as they come, unlike in kernel.cpp. Every formula is a short chain of
> // weighted means and dot products, so a fixed allowance (`err` below) covers their rounding. It is
> // about ten times what counting the operations gives.
> #include "fieldgeom/brep/patch.h"
>
> #include <algorithm>
> #include <cmath>
> #include <utility>
>
> #include "fieldgeom/brep/tessellate.h"
> #include "patch_math.h"
>
> namespace fg::brep {
> namespace {
>
> constexpr double kInf = std::numeric_limits<double>::infinity();
> constexpr double kEps = 1.1102230246251565e-16;
> constexpr double kHalfRoot = 0.70710678118654752440;  // the cosine of 45 degrees
>
> Control mix(const Control& a, const Control& b, double t) {
>   const double s = 1.0 - t;
>   return {s * a.x + t * b.x, s * a.y + t * b.y, s * a.z + t * b.z, s * a.w + t * b.w};
> }
> Control weighted(const Vec3& p, double w) { return {w * p.x, w * p.y, w * p.z, w}; }
> Control moved(const Control& c, const Vec3& by) {
>   return {c.x + c.w * by.x, c.y + c.w * by.y, c.z + c.w * by.z, c.w};
> }
>
> // A B-spline curve's control points as those of its pieces between two knots, degree + 1 for each.
> // `line` holds its points with their weights, `step` apart.
> void to_pieces(const Control* line, std::size_t step, std::size_t count, int degree,
>                const std::vector<double>& knots, std::vector<Control>& out) {
>   Control d[kMaxSurfaceDegree + 1];
>   const auto p = static_cast<std::size_t>(degree);
>   for (std::size_t k = p; k < count; ++k) {
>     const double a = knots[k];
>     const double b = knots[k + 1];
>     if (!(b > a)) {
>       continue;
>     }
>     // Control point number j is what de Boor's scheme gives when it is fed a in some of its
>     // steps and b in j of them. Both lie between the two knots, so every step is a mean.
>     for (std::size_t j = 0; j <= p; ++j) {
>       for (std::size_t i = 0; i <= p; ++i) {
>         d[i] = line[(k - p + i) * step];
>       }
>       for (std::size_t r = 1; r <= p; ++r) {
>         const double t = r <= j ? b : a;
>         for (std::size_t i = p; i >= r; --i) {
>           const std::size_t at = k - p + i;
>           d[i] = mix(d[i - 1], d[i], (t - knots[at]) / (knots[at + p - r + 1] - knots[at]));
>         }
>       }
>       out.push_back(d[p]);
>     }
>   }
> }
>
> std::vector<double> cuts_of(const std::vector<double>& knots, std::size_t count, int degree) {
>   std::vector<double> out;
>   for (std::size_t k = static_cast<std::size_t>(degree); k <= count; ++k) {
>     if (out.empty() || knots[k] > out.back()) {
>       out.push_back(knots[k]);
>     }
>   }
>   return out;
> }
>
> bool sound(const std::vector<double>& knots, std::size_t count, int degree) {
>   const auto p = static_cast<std::size_t>(degree);
>   if (count < p + 1 || knots.size() != count + p + 1) {
>     return false;
>   }
>   for (std::size_t i = 0; i < knots.size(); ++i) {
>     if (!std::isfinite(knots[i]) || (i > 0 && knots[i] < knots[i - 1])) {
>       return false;
>     }
>   }
>   // A knot inside the range that counts more than `degree` times is a break.
>   for (std::size_t i = p + 1; i + p + 1 < knots.size(); ++i) {
>     if (knots[i] > knots[p] && knots[i + p] < knots[count] && knots[i + p] == knots[i]) {
>       return false;
>     }
>   }
>   return knots[count] > knots[p];
> }
>
> const char* from_spline(const BSplineSurface& b, PatchSurface& out) {
>   if (b.degree_u < 1 || b.degree_v < 1 || b.degree_u > kMaxSurfaceDegree ||
>       b.degree_v > kMaxSurfaceDegree) {
>     return "has a degree above the highest that is evaluated";
>   }
>   const std::size_t rows = b.rows;
>   const std::size_t columns = rows != 0 ? b.points.size() / rows : 0;
>   out.du = static_cast<int>(b.degree_u);
>   out.dv = static_cast<int>(b.degree_v);
>   if (rows * columns != b.points.size() || !sound(b.knots_u, rows, out.du) ||
>       !sound(b.knots_v, columns, out.dv) ||
>       (!b.weights.empty() && b.weights.size() != b.points.size())) {
>     return "has data that do not fit together";
>   }
>   std::vector<Control> grid(b.points.size());
>   for (std::size_t i = 0; i < grid.size(); ++i) {
>     const double w = b.weights.empty() ? 1.0 : b.weights[i];
>     if (!(w > 0.0) || !std::isfinite(w) || !is_finite(b.points[i])) {
>       return "has a weight that is not positive or a point that is not finite";
>     }
>     out.rational = out.rational || (!b.weights.empty() && w != b.weights.front());
>     grid[i] = weighted(b.points[i], w);
>   }
>   if (!out.rational) {
>     for (std::size_t i = 0; i < grid.size(); ++i) {
>       grid[i] = weighted(b.points[i], 1.0);
>     }
>   }
>   // First along v in every row, then along u.
>   std::vector<Control> half;
>   for (std::size_t i = 0; i < rows; ++i) {
>     to_pieces(&grid[i * columns], 1, columns, out.dv, b.knots_v, half);
>   }
>   const std::size_t wide = half.size() / rows;
>   std::vector<Control> whole;
>   for (std::size_t j = 0; j < wide; ++j) {
>     to_pieces(&half[j], wide, rows, out.du, b.knots_u, whole);
>   }
>   const std::size_t tall = whole.size() / wide;
>   out.ku = cuts_of(b.knots_u, rows, out.du);
>   out.kv = cuts_of(b.knots_v, columns, out.dv);
>   const auto mu = static_cast<std::size_t>(out.du) + 1;
>   const auto mv = static_cast<std::size_t>(out.dv) + 1;
>   out.points.reserve(whole.size());
>   for (std::size_t i = 0; i < tall; i += mu) {
>     for (std::size_t j = 0; j < wide; j += mv) {
>       for (std::size_t a = 0; a < mu; ++a) {
>         for (std::size_t c = 0; c < mv; ++c) {
>           out.points.push_back(whole[(j + c) * tall + i + a]);
>         }
>       }
>     }
>   }
>   return nullptr;
> }
>
> // The curve that a surface of revolution or of extrusion sweeps, as pieces.
> struct Profile {
>   int degree = 1;
>   std::vector<double> cuts;
>   std::vector<Control> points;  // degree + 1 for each piece
> };
>
> Profile ellipse(const Frame3& f, double a, double b) {
>   Profile out;
>   out.degree = 2;
>   const Vec3 way[5] = {a * f.x, b * f.y, -a * f.x, -b * f.y, a * f.x};
>   for (int k = 0; k < 4; ++k) {
>     out.points.push_back(weighted(f.origin + way[k], 1.0));
>     out.points.push_back(weighted(f.origin + way[k] + way[k + 1], kHalfRoot));
>     out.points.push_back(weighted(f.origin + way[k + 1], 1.0));
>     out.cuts.push_back(static_cast<double>(k));
>   }
>   out.cuts.push_back(4.0);
>   return out;
> }
>
> const char* profile_of(const Model& m, const Curve& c, double t0, double t1, Profile& out) {
>   switch (c.kind) {
>     case CurveKind::Line:
>       if (!(t1 > t0) || !std::isfinite(t0) || !std::isfinite(t1)) {
>         return "sweeps a line, and nothing says which part of it";
>       }
>       out.degree = 1;
>       out.cuts = {t0, t1};
>       out.points = {weighted(c.frame.origin + t0 * c.frame.x, 1.0),
>                     weighted(c.frame.origin + t1 * c.frame.x, 1.0)};
>       return nullptr;
>     case CurveKind::Circle:
>       out = ellipse(c.frame, c.params[0], c.params[0]);
>       return nullptr;
>     case CurveKind::Ellipse:
>       out = ellipse(c.frame, c.params[0], c.params[1]);
>       return nullptr;
>     case CurveKind::BSpline: {
>       if (c.spline >= m.splines.size()) {
>         return "sweeps a curve whose data could not be read";
>       }
>       const BSplineCurve& s = m.splines[c.spline];
>       if (s.degree < 1 || s.degree > kMaxSurfaceDegree) {
>         return "sweeps a curve of a degree above the highest that is evaluated";
>       }
>       out.degree = static_cast<int>(s.degree);
>       if (!sound(s.knots, s.points.size(), out.degree) ||
>           (!s.weights.empty() && s.weights.size() != s.points.size())) {
>         return "sweeps a curve whose data do not fit together";
>       }
>       std::vector<Control> line;
>       for (std::size_t i = 0; i < s.points.size(); ++i) {
>         const double w = s.weights.empty() ? 1.0 : s.weights[i];
>         if (!(w > 0.0) || !std::isfinite(w) || !is_finite(s.points[i])) {
>           return "sweeps a curve with a weight that is not positive or a point that is not finite";
>         }
>         line.push_back(weighted(s.points[i], w));
>       }
>       to_pieces(line.data(), 1, line.size(), out.degree, s.knots, out.points);
>       out.cuts = cuts_of(s.knots, s.points.size(), out.degree);
>       return nullptr;
>     }
>     default:
>       return "sweeps a curve of a kind that is not read for it";
>   }
> }
>
> // Points along the face's boundary. Empty: nothing bounds it, or an edge cannot be followed.
> std::vector<Vec3> boundary_points(const Model& m, const Face& face) {
>   std::vector<Vec3> out;
>   for (const Loop& loop : face.loops) {
>     if (loop.coedges.empty() && loop.vertex < m.vertices.size()) {
>       out.push_back(m.vertices[loop.vertex].point);
>     }
>     for (const CoEdge& ce : loop.coedges) {
>       if (ce.edge >= m.edges.size()) {
>         return {};
>       }
>       const Edge& e = m.edges[ce.edge];
>       const int steps = steps_along(m, e);
>       for (int k = 0; k <= steps; ++k) {
>         Vec3 p;
>         if (!point_on(m, e, e.t0 + (e.t1 - e.t0) * k / std::max(steps, 1), p) || !is_finite(p)) {
>           return {};
>         }
>         out.push_back(p);
>       }
>     }
>   }
>   return out;
> }
>
> // The corners of the box of those points.
> std::vector<Vec3> boundary_corners(const Model& m, const Face& face) {
>   const std::vector<Vec3> points = boundary_points(m, face);
>   if (points.empty()) {
>     return {};
>   }
>   Box3 box{points[0], points[0]};
>   for (const Vec3& p : points) {
>     box = hull(box, Box3{p, p});
>   }
>   // Between two samples an edge may reach a little farther.
>   const double more = 0.02 * norm(box.hi - box.lo) + 1e-6;
>   std::vector<Vec3> out;
>   for (int k = 0; k < 8; ++k) {
>     out.push_back({(k & 1) != 0 ? box.hi.x + more : box.lo.x - more,
>                    (k & 2) != 0 ? box.hi.y + more : box.lo.y - more,
>                    (k & 4) != 0 ? box.hi.z + more : box.lo.z - more});
>   }
>   return out;
> }
>
> struct Range {
>   double lo = kInf;
>   double hi = -kInf;
>   void add(double v) {
>     lo = std::min(lo, v);
>     hi = std::max(hi, v);
>   }
> };
>
> const char* from_extrusion(const Model& m, const Surface& s, const Face& face, PatchSurface& out) {
>   const std::vector<Vec3> corners = boundary_corners(m, face);
>   if (corners.empty()) {
>     return "has no end, and nothing bounds the face";
>   }
>   const Curve& c = m.curves[s.curve];
>   const Vec3 way = s.frame.z;
>   Range along;  // the part of a line that is swept
>   if (c.kind == CurveKind::Line) {
>     const Vec3 side = c.frame.x - dot(c.frame.x, way) * way;
>     const double len2 = dot(side, side);
>     if (!(len2 > 1e-12)) {
>       return "sweeps a line along itself";
>     }
>     for (const Vec3& p : corners) {
>       along.add(dot(p - c.frame.origin, side) / len2);
>     }
>   }
>   Profile profile;
>   if (const char* why = profile_of(m, c, along.lo, along.hi, profile)) {
>     return why;
>   }
>   Range height;
>   for (const Vec3& p : corners) {
>     for (const Control& q : profile.points) {
>       height.add(dot(p - Vec3{q.x / q.w, q.y / q.w, q.z / q.w}, way));
>     }
>   }
>   out.du = profile.degree;
>   out.dv = 1;
>   out.rational = std::any_of(profile.points.begin(), profile.points.end(),
>                              [](const Control& q) { return q.w != 1.0; });
>   out.ku = profile.cuts;
>   out.kv = {height.lo, height.hi};
>   out.open = c.kind == CurveKind::Line ? 15 : 12;
>   for (const Control& q : profile.points) {
>     out.points.push_back(moved(q, height.lo * way));
>     out.points.push_back(moved(q, height.hi * way));
>   }
>   return nullptr;
> }
>
> // A curve that meets its axis sweeps a surface that runs together in a point there, and a face
> // never goes through such a point. Cuts the curve at those places and keeps the stretch that the
> // face is on.
> const char* keep_one_stretch(const Model& m, const Face& face, const Vec3& o, const Vec3& z,
>                              Profile& c) {
>   const auto n = static_cast<std::size_t>(c.degree) + 1;
>   const std::size_t pieces = c.points.size() / n;
>   const auto flat = [&](const Vec3& p) {  // how far from the axis, and how high
>     return std::pair{norm(cross(p - o, z)), dot(p - o, z)};
>   };
>   const auto at = [&](const Profile& q, std::size_t piece, double t) {
>     return patch::place(patch::evaluate(&q.points[piece * n], q.degree, 0, t, 0.0).at);
>   };
>   double size = 0.0;
>   for (const Control& q : c.points) {
>     size = std::max(size, norm(patch::place(q) - o));
>   }
>   const double on_axis = 1e-7 * (1.0 + size);
>   constexpr int kSteps = 64;
>   struct Place {
>     std::size_t piece;
>     double t;
>   };
>   std::vector<Place> cuts;  // inside the curve only
>   for (std::size_t i = 0; i < pieces; ++i) {
>     const auto radius = [&](double t) { return flat(at(c, i, t)).first; };
>     for (int k = 0; k <= kSteps; ++k) {
>       double lo = std::max(0.0, (k - 1.0) / kSteps);
>       double hi = std::min(1.0, (k + 1.0) / kSteps);
>       const double here = radius(static_cast<double>(k) / kSteps);
>       if (here > radius(lo) || here > radius(hi) || here > 0.2 * size + on_axis) {
>         continue;
>       }
>       for (int round = 0; round < 60; ++round) {
>         const double a = lo + (hi - lo) / 3.0;
>         const double b = hi - (hi - lo) / 3.0;
>         (radius(a) <= radius(b) ? hi : lo) = radius(a) <= radius(b) ? b : a;
>       }
>       double t = 0.5 * (lo + hi);
>       t = t < 1e-7 ? 0.0 : (t > 1.0 - 1e-7 ? 1.0 : t);
>       if (radius(t) > on_axis || (t == 0.0 && i == 0) || (t == 1.0 && i + 1 == pieces)) {
>         continue;
>       }
>       const Place cut = t == 1.0 ? Place{i + 1, 0.0} : Place{i, t};
>       if (cuts.empty() || cut.piece != cuts.back().piece || cut.t - cuts.back().t > 1e-6) {
>         cuts.push_back(cut);
>       }
>     }
>   }
>   if (cuts.empty()) {
>     return nullptr;
>   }
>   std::vector<Profile> stretches;
>   Place from{0, 0.0};
>   cuts.push_back({pieces, 0.0});
>   for (const Place& to : cuts) {
>     Profile one;
>     one.degree = c.degree;
>     const auto param = [&](const Place& q) {
>       return q.piece == pieces ? c.cuts[pieces]
>                                : c.cuts[q.piece] + q.t * (c.cuts[q.piece + 1] - c.cuts[q.piece]);
>     };
>     one.cuts.push_back(param(from));
>     for (std::size_t i = from.piece; i < pieces && i <= to.piece; ++i) {
>       const double t0 = i == from.piece ? from.t : 0.0;
>       const double t1 = i == to.piece ? to.t : 1.0;
>       if (!(t1 > t0)) {
>         continue;
>       }
>       std::vector<Control> part(c.points.begin() + static_cast<std::ptrdiff_t>(i * n),
>                                 c.points.begin() + static_cast<std::ptrdiff_t>((i + 1) * n));
>       if (t0 > 0.0 || t1 < 1.0) {
>         patch::keep(part.data(), c.degree, 0, 0, t0, t1);
>       }
>       one.points.insert(one.points.end(), part.begin(), part.end());
>       one.cuts.push_back(i == to.piece ? param(to) : c.cuts[i + 1]);
>     }
>     stretches.push_back(std::move(one));
>     from = to;
>   }
>   // A closed curve that does not start on the axis: its last stretch goes on with its first.
>   if (norm(patch::place(c.points.front()) - patch::place(c.points.back())) <= 10.0 * on_axis &&
>       flat(patch::place(c.points.front())).first > on_axis) {
>     Profile& last = stretches.back();
>     const Profile& first = stretches.front();
>     const double shift = c.cuts.back() - c.cuts.front();
>     last.points.insert(last.points.end(), first.points.begin(), first.points.end());
>     for (std::size_t i = 1; i < first.cuts.size(); ++i) {
>       last.cuts.push_back(first.cuts[i] + shift);
>     }
>     stretches.erase(stretches.begin());
>   }
>   // How far the boundary is from each stretch, at most.
>   const std::vector<Vec3> boundary = boundary_points(m, face);
>   std::size_t best = 0;
>   double off = kInf;
>   double next = kInf;
>   for (std::size_t k = 0; k < stretches.size(); ++k) {
>     std::vector<std::pair<double, double>> line;
>     for (std::size_t i = 0; i * n < stretches[k].points.size(); ++i) {
>       for (int j = 0; j <= kSteps; ++j) {
>         line.push_back(flat(at(stretches[k], i, static_cast<double>(j) / kSteps)));
>       }
>     }
>     double worst = 0.0;
>     for (const Vec3& p : boundary) {
>       const auto [r, high] = flat(p);
>       double least = kInf;
>       for (std::size_t i = 0; i + 1 < line.size(); ++i) {
>         const double dr = line[i + 1].first - line[i].first;
>         const double dz = line[i + 1].second - line[i].second;
>         const double len = dr * dr + dz * dz;
>         const double t =
>             len > 0.0 ? std::clamp(((r - line[i].first) * dr + (high - line[i].second) * dz) / len,
>                                    0.0, 1.0)
>                       : 0.0;
>         least = std::min(least, hypot2(line[i].first + t * dr - r, line[i].second + t * dz - high));
>       }
>       worst = std::max(worst, least);
>     }
>     if (worst < off) {
>       next = off;
>       off = worst;
>       best = k;
>     } else {
>       next = std::min(next, worst);
>     }
>   }
>   if (stretches.size() > 1 && !(next > off + 1e-3 * size)) {
>     return "passes over the same points twice, and nothing says which time is meant";
>   }
>   c = std::move(stretches[best]);
>   return nullptr;
> }
>
> const char* from_revolution(const Model& m, const Surface& s, const Face& face, PatchSurface& out) {
>   const Curve& c = m.curves[s.curve];
>   const Vec3 o = s.frame.origin;
>   const Vec3 z = s.frame.z;
>   Range along;
>   if (c.kind == CurveKind::Line) {
>     const std::vector<Vec3> corners = boundary_corners(m, face);
>     if (corners.empty()) {
>       return "has no end, and nothing bounds the face";
>     }
>     const Vec3 from = c.frame.origin - o;
>     const double up = dot(c.frame.x, z);
>     if (std::fabs(up) > 0.1) {
>       for (const Vec3& p : corners) {
>         along.add(dot(p - o - from, z) / up);
>       }
>     } else {
>       double far = 0.0;
>       for (const Vec3& p : corners) {
>         far = std::max(far, norm(cross(p - o, z)));
>       }
>       const double most = 1.01 * (far + norm(cross(from, z)));
>       along.add(-most);
>       along.add(most);
>     }
>     // Where the line comes nearest to the axis. The tip of a cone belongs to the face when
>     // nothing bounds the face on that side.
>     const Vec3 out_by = c.frame.x - up * z;
>     const double tip = -dot(from, out_by) / dot(out_by, out_by);
>     if (dot(out_by, out_by) > 1e-12 && std::fabs(tip - along.lo) < 1e3 * (along.hi - along.lo)) {
>       along.add(tip);
>     }
>   }
>   Profile profile;
>   if (const char* why = profile_of(m, c, along.lo, along.hi, profile)) {
>     return why;
>   }
>   if (const char* why = keep_one_stretch(m, face, o, z, profile)) {
>     return why;
>   }
>   if (c.kind == CurveKind::Line) {
>     const double size = std::fabs(along.lo) + std::fabs(along.hi) + norm(c.frame.origin - o);
>     const auto open = [&](const Control& q) {
>       return norm(cross(patch::place(q) - o, z)) > 1e-6 * (1.0 + size);
>     };
>     out.open = static_cast<std::uint8_t>((open(profile.points.front()) ? 4 : 0) |
>                                          (open(profile.points.back()) ? 8 : 0));
>   }
>   out.du = 2;
>   out.dv = profile.degree;
>   out.rational = true;
>   out.ku = {0.0, 1.0, 2.0, 3.0, 4.0};
>   out.kv = profile.cuts;
>   const std::size_t n = static_cast<std::size_t>(profile.degree) + 1;
>   for (int quarter = 0; quarter < 4; ++quarter) {
>     for (std::size_t piece = 0; piece * n < profile.points.size(); ++piece) {
>       for (int a = 0; a < 3; ++a) {
>         for (std::size_t b = 0; b < n; ++b) {
>           const Control& q = profile.points[piece * n + b];
>           // From the axis to the control point, all of it times the weight.
>           const Vec3 d = Vec3{q.x, q.y, q.z} - q.w * o;
>           const Vec3 axis = q.w * o + dot(d, z) * z;
>           const Vec3 out0 = d - dot(d, z) * z;
>           const Vec3 out1 = cross(z, out0);
>           const Vec3 turned[5] = {out0, out1, -out0, -out1, out0};
>           if (a == 1) {
>             const Vec3 p = kHalfRoot * (axis + turned[quarter] + turned[quarter + 1]);
>             out.points.push_back({p.x, p.y, p.z, kHalfRoot * q.w});
>           } else {
>             const Vec3 p = axis + turned[a == 0 ? quarter : quarter + 1];
>             out.points.push_back({p.x, p.y, p.z, q.w});
>           }
>         }
>       }
>     }
>   }
>   return nullptr;
> }
>
> }  // namespace
>
> const char* patches_of(const Model& m, const Face& face, PatchSurface& out) {
>   out = {};
>   if (face.surface >= m.surfaces.size()) {
>     return "could not be read";
>   }
>   const Surface& s = m.surfaces[face.surface];
>   const char* why = nullptr;
>   if (s.kind == SurfaceKind::BSpline) {
>     if (s.spline >= m.spline_surfaces.size()) {
>       return "is a B-spline surface whose data could not be read";
>     }
>     why = from_spline(m.spline_surfaces[s.spline], out);
>   } else if (s.kind == SurfaceKind::Extrusion || s.kind == SurfaceKind::Revolution) {
>     if (s.curve >= m.curves.size()) {
>       return "sweeps a curve that could not be read";
>     }
>     why = s.kind == SurfaceKind::Extrusion ? from_extrusion(m, s, face, out)
>                                            : from_revolution(m, s, face, out);
>   } else {
>     return "is not of a kind that is evaluated";
>   }
>   if (why != nullptr) {
>     return why;
>   }
>   double most = 0.0;
>   double least_w = kInf;
>   double most_w = 0.0;
>   for (const Control& q : out.points) {
>     if (!(q.w > 0.0) || !std::isfinite(q.x + q.y + q.z + q.w)) {
>       return "has numbers that are not finite";
>     }
>     most = std::max({most, std::fabs(q.x / q.w), std::fabs(q.y / q.w), std::fabs(q.z / q.w)});
>     least_w = std::min(least_w, q.w);
>     most_w = std::max(most_w, q.w);
>   }
>   if (!(most_w / least_w < 1e6)) {
>     return "has weights that are too far apart";
>   }
>   // Each step of the scheme above is a mean of two numbers no larger than `most`, with a
>   // rounding of a few units in the last place.
>   out.error = 8.0 * (out.du + out.dv + 4) * kEps * (1.0 + most) * (most_w / least_w);
>   return nullptr;
> }
>
> bool PatchFace::middle(std::size_t leaf, Vec3& at, Vec3& normal) const {
>   const double u = 0.5 * (leaves_[leaf].u0 + leaves_[leaf].u1);
>   const double v = 0.5 * (leaves_[leaf].v0 + leaves_[leaf].v1);
>   const SurfacePoint q = point_at(surface_, u, v);
>   const Vec3 n = cross(q.u, q.v);
>   const double length = norm(n);
>   if (!(length > 0.0) || inside(u, v) != Tri::Yes) {
>     return false;
>   }
>   at = q.at;
>   normal = n / length;
>   return true;
> }
>
> SurfacePoint point_at(const PatchSurface& s, double u, double v) {
>   double a = 0.0;
>   double b = 0.0;
>   const std::size_t i = patch::cell(s.ku, u, a);
>   const std::size_t j = patch::cell(s.kv, v, b);
>   const std::size_t at = (i * (s.kv.size() - 1) + j) * static_cast<std::size_t>(s.size());
>   const SurfacePoint q = patch::divided(patch::evaluate(&s.points[at], s.du, s.dv, a, b));
>   const double pu = 1.0 / (s.ku[i + 1] - s.ku[i]);
>   const double pv = 1.0 / (s.kv[j + 1] - s.kv[j]);
>   return {q.at, pu * q.u, pv * q.v, (pu * pu) * q.uu, (pu * pv) * q.uv, (pv * pv) * q.vv};
> }
>
> // ------------------------------------------------------------------------------ the nearest point
>
> // Looks for the low points of the distance on the parts of one face.
> class PatchSolver {
>  public:
>   PatchSolver(const PatchFace& f, const Vec3& p, double limit, bool trimmed)
>       : f_(f),
>         p_(p),
>         best_(limit),
>         trimmed_(trimmed),
>         size_(static_cast<std::size_t>(f.surface_.size())),
>         err_(f.surface_.error +
>              64.0 * kEps * (1.0 + f.reach_ + std::fabs(p.x) + std::fabs(p.y) + std::fabs(p.z))) {}
>
>   PatchFoot run() {
>     found().clear();
>     if (f_.nodes_.empty()) {
>       return {};
>     }
>     std::uint32_t stack[64];
>     int depth = 0;
>     stack[depth++] = 0;
>     while (depth > 0) {
>       const PatchFace::Node& node = f_.nodes_[stack[--depth]];
>       if (away(node.box) > best_) {
>         continue;
>       }
>       if (node.child[0] == kNoIndex) {
>         for (std::uint32_t i = 0; i < node.count; ++i) {
>           leaf(f_.leaves_[node.first + i]);
>         }
>         continue;
>       }
>       const bool left = away(f_.nodes_[node.child[0]].box) <= away(f_.nodes_[node.child[1]].box);
>       stack[depth++] = node.child[left ? 1 : 0];
>       stack[depth++] = node.child[left ? 0 : 1];
>     }
>     return answer();
>   }
>
>  private:
>   struct Part {
>     double u0, u1, v0, v1;
>     bool cut;
>     int depth;
>   };
>   // A place where the nearest point may be.
>   struct Found {
>     double lo;
>     double hi;
>     Vec3 at;
>     Vec3 normal;
>     double u, v;
>     int side;
>   };
>   static constexpr int kDeepest = 48;
>   static constexpr int kMostParts = 60;  // on the stack: one more for every cut
>
>   static std::vector<Found>& found() {
>     thread_local std::vector<Found> list;
>     return list;
>   }
>   // Room for the control points of the parts on the stack.
>   Control* room(int slot) const {
>     thread_local std::vector<Control> all;
>     const std::size_t needed = static_cast<std::size_t>(kMostParts + 2) * size_;
>     if (all.size() < needed) {
>       all.resize(needed);
>     }
>     return &all[static_cast<std::size_t>(slot) * size_];
>   }
>
>   double away(const Box3& b) const {
>     const double dx = std::max({b.lo.x - p_.x, p_.x - b.hi.x, 0.0});
>     const double dy = std::max({b.lo.y - p_.y, p_.y - b.hi.y, 0.0});
>     const double dz = std::max({b.lo.z - p_.z, p_.z - b.hi.z, 0.0});
>     return std::sqrt(dx * dx + dy * dy + dz * dz) * (1.0 - 1e-14);
>   }
>
>   // A lower bound of the distance to the part: how far it is at least along the way n.
>   double along(const Control* c, const Vec3& n) const {
>     const double at = dot(p_, n);
>     double least = kInf;
>     for (std::size_t i = 0; i < size_; ++i) {
>       const double one = (c[i].x * n.x + c[i].y * n.y + c[i].z * n.z) / c[i].w - at;
>       least = std::min(least, one);
>     }
>     return least - err_;
>   }
>
>   void leaf(const PatchFace::Leaf& l) {
>     if (away(l.box) > best_) {
>       return;
>     }
>     Part parts[kMostParts];
>     parts[0] = {l.u0, l.u1, l.v0, l.v1, l.cut && trimmed_, 0};
>     const Control* from = &f_.points_[l.first];
>     std::copy(from, from + size_, room(0));
>     int count = 1;
>     while (count > 0) {
>       const Part part = parts[--count];
>       Control* c = room(count);
>       const int by = settle(part, c);
>       if (by < 0) {
>         continue;
>       }
>       // Cut in two. The half whose middle is nearer is looked at first, so it goes on top.
>       Part half[2] = {part, part};
>       ++half[0].depth;
>       ++half[1].depth;
>       if (by == 0) {
>         half[0].u1 = half[1].u0 = 0.5 * (part.u0 + part.u1);
>       } else {
>         half[0].v1 = half[1].v0 = 0.5 * (part.v0 + part.v1);
>       }
>       Control* low = room(kMostParts);
>       Control* high = room(kMostParts + 1);
>       patch::halve(c, f_.surface_.du, f_.surface_.dv, by, low, high);
>       const bool first = middle(low) <= middle(high);
>       for (const int k : {first ? 1 : 0, first ? 0 : 1}) {
>         Part& h = half[k];
>         if (h.cut && !f_.meets(h.u0, h.u1, h.v0, h.v1)) {
>           if (f_.inside(0.5 * (h.u0 + h.u1), 0.5 * (h.v0 + h.v1)) != Tri::Yes) {
>             continue;
>           }
>           h.cut = false;
>         }
>         if (count >= kMostParts) {
>           // Never met: a part is at most kDeepest deep. What is left out must still be told.
>           add({0.0, kInf, p_, {}, h.u0, h.v0, 0});
>           continue;
>         }
>         const Control* kept = k == 0 ? low : high;
>         std::copy(kept, kept + size_, room(count));
>         parts[count++] = h;
>       }
>     }
>   }
>
>   // How far the middle of the part's corners is, squared.
>   double middle(const Control* c) const {
>     const auto dv = static_cast<std::size_t>(f_.surface_.dv);
>     const Vec3 m = 0.25 * (patch::place(c[0]) + patch::place(c[dv]) +
>                            patch::place(c[size_ - 1 - dv]) + patch::place(c[size_ - 1]));
>     return dot(m - p_, m - p_);
>   }
>
>   void add(const Found& f) {
>     if (!(f.lo > best_)) {
>       found().push_back(f);
>     }
>   }
>
>   // Settles a part and returns -1, or says how to cut it: 0 in u, 1 in v.
>   int settle(const Part& part, const Control* c) {
>     const int du = f_.surface_.du;
>     const int dv = f_.surface_.dv;
>     // The control point nearest to p is where the search starts.
>     std::size_t start = 0;
>     double least = kInf;
>     Box3 box{{kInf, kInf, kInf}, {-kInf, -kInf, -kInf}};
>     for (std::size_t i = 0; i < size_; ++i) {
>       const Vec3 q = patch::place(c[i]);
>       const double d = dot(q - p_, q - p_);
>       if (d < least) {
>         least = d;
>         start = i;
>       }
>       box.lo = {std::min(box.lo.x, q.x), std::min(box.lo.y, q.y), std::min(box.lo.z, q.z)};
>       box.hi = {std::max(box.hi.x, q.x), std::max(box.hi.y, q.y), std::max(box.hi.z, q.z)};
>     }
>     if (away(box) - err_ > best_) {
>       return -1;
>     }
>     const Vec3 m = 0.5 * (box.lo + box.hi) - p_;
>     const double far = norm(m);
>     if (far > 0.0 && along(c, m / far) > best_) {
>       return -1;
>     }
>     double s = static_cast<double>(start / (static_cast<std::size_t>(dv) + 1)) / du;
>     double t = static_cast<double>(start % (static_cast<std::size_t>(dv) + 1)) / dv;
>     const patch::Jet jet = patch::low_point(c, du, dv, p_, s, t);
>     const SurfacePoint at = patch::divided(jet);
>     const Vec3 way = p_ - at.at;
>     const double r = norm(way);
>     const double u = part.u0 + s * (part.u1 - part.u0);
>     const double v = part.v0 + t * (part.v1 - part.v0);
>     const Tri in = part.cut ? f_.inside(u, v) : Tri::Yes;
>     if (in == Tri::Yes) {
>       best_ = std::min(best_, r + err_);
>     }
>     Found here{0.0, in == Tri::Yes ? r + err_ : kInf, at.at, {}, u, v, 0};
>     const Vec3 n = cross(at.u, at.v);
>     const double len = norm(n);
>     // Where the surface shrinks to a point, as on the axis of a dome, one of the two derivatives is
>     // nothing but rounding, and so is the normal.
>     const double noise = 4.0 * std::max(du, dv) * err_;
>     if (len > 10.0 * noise * (norm(at.u) + norm(at.v))) {
>       here.normal = n / len;
>       const double up = dot(way, here.normal);
>       here.side = r > 4.0 * err_ && std::fabs(up) > 0.9 * r ? (up > 0.0 ? 1 : -1) : 0;
>     }
>     double lower = 0.0;
>     if (patch::one_low_point(c, du, dv, p_, jet, r, s, t, err_, lower)) {
>       here.lo = std::max(0.0, lower - err_);
>       // When the only low point is outside the face, the face's nearest point on this part is on
>       // its boundary. So it is when the surface ends there, next to the boundary.
>       const std::vector<double>& ku = f_.surface_.ku;
>       const std::vector<double>& kv = f_.surface_.kv;
>       const bool end =
>           ((f_.ends_ & 1) != 0 && u <= ku.front()) || ((f_.ends_ & 2) != 0 && u >= ku.back()) ||
>           ((f_.ends_ & 4) != 0 && v <= kv.front()) || ((f_.ends_ & 8) != 0 && v >= kv.back());
>       if (in == Tri::Yes || (in == Tri::Maybe && !end)) {
>         add(here);
>       }
>       return -1;
>     } else if (r > 0.0) {
>       here.lo = std::max(0.0, along(c, -way / r));
>       here.lo = std::max(here.lo, lower - err_);
>       if (here.lo > best_) {
>         return -1;
>       }
>     }
>     --budget_;
>     if (here.lo >= best_ - gap() || part.depth >= kDeepest || budget_ < -kBudget) {
>       add(here);
>       return -1;
>     }
>     return patch::longer(c, du, dv);
>   }
>
>   // What may stay open. It grows once a point has used up its share of cuts.
>   double gap() const {
>     return budget_ >= 0 ? kPatchGap : kPatchGap * (1.0 - 32.0 * budget_ / kBudget);
>   }
>
>   PatchFoot answer() const {
>     PatchFoot out;
>     bool agree = true;
>     for (const Found& f : found()) {
>       if (f.lo > best_) {
>         continue;
>       }
>       const bool first = !(out.lo < kInf);
>       agree = agree && f.side != 0 && (first || f.side == out.side);
>       out.side = f.side;
>       out.lo = std::min(out.lo, f.lo);
>       if (first || f.hi < out.hi) {
>         out.hi = f.hi;
>         out.at = f.at;
>         out.normal = f.normal;
>         out.u = f.u;
>         out.v = f.v;
>       }
>     }
>     if (!agree) {
>       out.side = 0;
>     }
>     return out;
>   }
>
>   static constexpr int kBudget = 4000;
>
>   const PatchFace& f_;
>   Vec3 p_;
>   double best_;
>   bool trimmed_;
>   std::size_t size_;
>   double err_;
>   int budget_ = kBudget;
> };
>
> PatchFoot PatchFace::nearest(const Vec3& p, double limit) const {
>   return PatchSolver(*this, p, limit, true).run();
> }
> PatchFoot PatchFace::nearest_untrimmed(const Vec3& p) const {
>   return PatchSolver(*this, p, kInf, false).run();
> }
>
> bool PatchFace::normal_near(const Vec3& x, double off, IVec3& normal) const {
>   const PatchFoot foot = nearest_untrimmed(x);
>   if (!(foot.hi < kInf) || !(norm(foot.normal) > 0.0)) {
>     return false;
>   }
>   const SurfacePoint q = point_at(surface_, foot.u, foot.v);
>   const double e = dot(q.u, q.u);
>   const double g = dot(q.v, q.v);
>   const double f = dot(q.u, q.v);
>   const double rest = 1.0 - f * f / (e * g);
>   if (!(e > 0.0) || !(g > 0.0) || !(rest > 1e-6)) {
>     return false;
>   }
>   // How fast the normal turns: at most this much for each millimetre.
>   const double bend =
>       (std::fabs(dot(q.uu, foot.normal)) / e + std::fabs(dot(q.vv, foot.normal)) / g +
>        2.0 * std::fabs(dot(q.uv, foot.normal)) / std::sqrt(e * g)) /
>       rest;
>   const double turn = 2.0 * bend * (off + foot.hi) + 1e-9;
>   if (!(turn < 0.3)) {
>     return false;
>   }
>   normal = inflate(IVec3(foot.normal), turn);
>   return true;
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[PatchFacemiddle()]] - `contains` [EXTRACTED]
- [[PatchFacenearest()]] - `contains` [EXTRACTED]
- [[PatchFacenearest_untrimmed()]] - `contains` [EXTRACTED]
- [[PatchFacenormal_near()]] - `contains` [EXTRACTED]
- [[PatchSolver]] - `contains` [EXTRACTED]
- [[Profile_1]] - `contains` [EXTRACTED]
- [[Range_2]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[boundary_corners()]] - `contains` [EXTRACTED]
- [[boundary_points()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cuts_of()]] - `contains` [EXTRACTED]
- [[ellipse()]] - `contains` [EXTRACTED]
- [[from_extrusion()]] - `contains` [EXTRACTED]
- [[from_revolution()]] - `contains` [EXTRACTED]
- [[from_spline()]] - `contains` [EXTRACTED]
- [[keep_one_stretch()]] - `contains` [EXTRACTED]
- [[mix()]] - `contains` [EXTRACTED]
- [[moved()]] - `contains` [EXTRACTED]
- [[patch.h]] - `imports` [EXTRACTED]
- [[patch_math.h]] - `imports` [EXTRACTED]
- [[patches_of()]] - `contains` [EXTRACTED]
- [[point_at()]] - `contains` [EXTRACTED]
- [[profile_of()]] - `contains` [EXTRACTED]
- [[sound()]] - `contains` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[to_pieces()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[weighted()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116