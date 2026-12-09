---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Community 173"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# tessellate.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/tessellate.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp) · 440 lines

Recent commits:

- 2026-12-06 · `8802062b1` · brep: find a vertex on a closed B-spline curve from every low point, not the first
- 2026-12-06 · `4be2b1e89` · step, brep: read hyperbolas and parabolas, read B-spline edge curves as known geometry
- 2026-12-05 · `4b9f58050` · brep: a cone face that holds its apex with nothing there reaches the apex
- 2026-12-03 · `936aa5bdc` · P1: exact boxes along arcs, saved views are not placements, census kinds
- 2026-12-03 · `2e072c142` · P1: B-spline edge curves read as data, edges as polylines, extents

> [!abstract]- Full source (440 lines)
> ```cpp
> #include "fieldgeom/brep/tessellate.h"
>
> #include <algorithm>
> #include <cmath>
>
> #include "fieldgeom/brep/check.h"
>
> namespace fg::brep {
> namespace {
>
> constexpr double kPi = 3.1415926535897932384626433832795;
> constexpr std::uint32_t kMaxDegree = 32;
> constexpr std::uint32_t kMaxPieces = 4096;  // of one stretch between two knots
>
> bool usable(const BSplineCurve& c) {
>   return c.degree >= 1 && c.degree <= kMaxDegree && c.points.size() > c.degree &&
>          c.knots.size() == c.points.size() + c.degree + 1 &&
>          (c.weights.empty() || c.weights.size() == c.points.size());
> }
> double low(const BSplineCurve& c) { return c.knots[c.degree]; }
> double high(const BSplineCurve& c) { return c.knots[c.points.size()]; }
>
> double distance_to_chord(Vec3 p, Vec3 a, Vec3 b) {
>   const Vec3 d = b - a;
>   const double len2 = dot(d, d);
>   const double s = len2 > 0.0 ? std::clamp(dot(p - a, d) / len2, 0.0, 1.0) : 0.0;
>   return norm(p - (a + s * d));
> }
>
> void grow(Extent& e, Vec3 p) {
>   if (!is_finite(p)) return;  // a placement far outside the range of numbers: never in a box
>   if (!e.valid) {
>     e.min = e.max = p;
>     e.valid = true;
>     return;
>   }
>   e.min = {std::min(e.min.x, p.x), std::min(e.min.y, p.y), std::min(e.min.z, p.z)};
>   e.max = {std::max(e.max.x, p.x), std::max(e.max.y, p.y), std::max(e.max.z, p.z)};
> }
>
> // Cuts a smooth stretch of a curve, from s0 up to s1, into equal pieces and appends the
> // parameters where they end. `at` gives the curve's point at a parameter. The pieces are made
> // finer until the curve lies within three quarters of `tol` of each chord at a quarter, a half
> // and three quarters of the piece. False when the curve has no finite points there.
> template <typename At>
> bool cut(const At& at, bool straight, double s0, double s1, double tol, std::vector<double>& ts) {
>   std::uint32_t pieces = 1;
>   if (!straight) {
>     const double goal = 0.75 * tol;
>     // A first guess from how much the curve bends: the chord of a piece of width w misses the
>     // curve by about w * w / 8 times its second derivative.
>     double bend = 0.0;
>     const double h = (s1 - s0) / 4;
>     for (int i = 1; i <= 3; ++i) {
>       const Vec3 d = at(s0 + (i - 1) * h) - 2.0 * at(s0 + i * h) + at(s0 + (i + 1) * h);
>       bend = std::max(bend, norm(d));
>     }
>     if (!std::isfinite(bend)) return false;
>     pieces = static_cast<std::uint32_t>(
>         std::clamp(std::ceil(std::sqrt(2.0 * bend / goal)), 1.0, double{kMaxPieces}));
>     for (;;) {
>       bool fine = true;
>       Vec3 a = at(s0);
>       for (std::uint32_t i = 0; i < pieces && fine; ++i) {
>         const double w = (s1 - s0) / pieces;
>         const Vec3 b = at(s0 + w * (i + 1));
>         for (const double part : {0.25, 0.5, 0.75}) {
>           const double miss = distance_to_chord(at(s0 + w * (i + part)), a, b);
>           if (!std::isfinite(miss)) return false;
>           fine = fine && miss <= goal;
>         }
>         a = b;
>       }
>       if (fine || pieces >= kMaxPieces) break;
>       pieces = std::min(kMaxPieces, pieces + pieces / 4 + 1);
>     }
>   }
>   for (std::uint32_t i = 1; i <= pieces; ++i) ts.push_back(s0 + (s1 - s0) * i / pieces);
>   return true;
> }
>
> // Appends the curve from parameter a to b (either order), without the point at a.
> bool stretch(const BSplineCurve& c, double a, double b, double tol, std::vector<Vec3>& out) {
>   const double lo = std::max(std::min(a, b), low(c));
>   const double hi = std::min(std::max(a, b), high(c));
>   if (!(hi > lo)) return true;
>   std::vector<double> ts;
>   const auto at = [&c](double t) { return point_at(c, t); };
>   // A curve of degree 1 is straight between its knots, with weights or without.
>   const bool straight = c.degree == 1;
>   for (std::size_t k = c.degree; k < c.points.size(); ++k) {
>     const double s0 = std::max(c.knots[k], lo);
>     const double s1 = std::min(c.knots[k + 1], hi);
>     if (s1 > s0 && !cut(at, straight, s0, s1, tol, ts)) return false;
>   }
>   if (b >= a) {
>     for (double t : ts) out.push_back(point_at(c, t));
>   } else {
>     for (std::size_t i = ts.size(); i-- > 1;) out.push_back(point_at(c, ts[i - 1]));
>     out.push_back(point_at(c, lo));
>   }
>   return true;
> }
>
> bool spline_polyline(const BSplineCurve& s, const Edge& e, double tol, std::vector<Vec3>& out) {
>   const double lo = low(s);
>   const double hi = high(s);
>   const std::size_t first = out.size();
>   out.push_back(point_at(s, std::clamp(e.t0, lo, hi)));
>   bool good = true;
>   if (e.t1 > hi) {  // upwards over the place where a closed curve starts
>     good = stretch(s, e.t0, hi, tol, out) && stretch(s, lo, e.t1 - (hi - lo), tol, out);
>   } else if (e.t1 < lo) {  // downwards over it
>     good = stretch(s, e.t0, lo, tol, out) && stretch(s, hi, e.t1 + (hi - lo), tol, out);
>   } else {
>     good = stretch(s, e.t0, e.t1, tol, out);
>   }
>   if (good && out.size() == first + 1) out.push_back(out.back());  // an edge of no length
>   for (std::size_t i = first; good && i < out.size(); ++i) good = is_finite(out[i]);
>   if (!good) out.resize(first);
>   return good;
> }
>
> // A hyperbola or a parabola edge: one smooth stretch.
> bool conic_polyline(const Curve& c, const Edge& e, double tol, std::vector<Vec3>& out) {
>   const auto at = [&c](double t) { return point_at(c, t); };
>   const double lo = std::min(e.t0, e.t1);
>   const double hi = std::max(e.t0, e.t1);
>   const std::size_t first = out.size();
>   std::vector<double> ts;
>   bool good = !(hi > lo) || cut(at, false, lo, hi, tol, ts);
>   out.push_back(at(e.t0));
>   if (e.t1 >= e.t0) {
>     for (double t : ts) out.push_back(at(t));
>   } else {
>     for (std::size_t i = ts.size(); i-- > 1;) out.push_back(at(ts[i - 1]));
>     out.push_back(at(lo));
>   }
>   if (out.size() == first + 1) out.push_back(out.back());  // an edge of no length
>   for (std::size_t i = first; good && i < out.size(); ++i) good = is_finite(out[i]);
>   if (!good) out.resize(first);
>   return good;
> }
>
> }  // namespace
>
> bool point_on(const Model& m, const Edge& e, double t, Vec3& out) noexcept {
>   if (e.curve >= m.curves.size()) return false;
>   const Curve& c = m.curves[e.curve];
>   if (is_conic(c.kind)) {
>     out = point_at(c, t);
>     return true;
>   }
>   if (c.kind != CurveKind::BSpline || c.spline >= m.splines.size()) return false;
>   const BSplineCurve& s = m.splines[c.spline];
>   if (!usable(s)) return false;
>   if (t > high(s)) {
>     t -= high(s) - low(s);
>   } else if (t < low(s)) {
>     t += high(s) - low(s);
>   }
>   out = point_at(s, t);
>   return true;
> }
>
> int steps_along(const Model& m, const Edge& e) noexcept {
>   if (e.curve >= m.curves.size()) return 0;
>   const Curve& c = m.curves[e.curve];
>   if (is_conic(c.kind)) return 16;
>   if (c.kind != CurveKind::BSpline || c.spline >= m.splines.size()) return 0;
>   const BSplineCurve& s = m.splines[c.spline];
>   if (!usable(s)) return 0;
>   return static_cast<int>(std::min<std::size_t>(16 * (s.points.size() - s.degree), 4096));
> }
>
> Vec3 point_at(const BSplineCurve& c, double t) noexcept {
>   if (!usable(c)) return {};
>   const std::uint32_t p = c.degree;
>   t = std::clamp(t, low(c), high(c));
>   // The stretch between two knots that holds t: the last k in [p, points - 1] with
>   // knots[k] <= t.
>   const auto from = c.knots.begin() + p;
>   const auto to = c.knots.begin() + static_cast<std::ptrdiff_t>(c.points.size());
>   std::size_t k = static_cast<std::size_t>(std::upper_bound(from, to, t) - c.knots.begin());
>   k = std::clamp<std::size_t>(k, p + 1, c.points.size()) - 1;
>   // At the curve's last parameter that stretch can be empty: the one before it ends there.
>   while (k > p && !(c.knots[k + 1] > c.knots[k])) --k;
>   // De Boor's scheme on the points times their weights, and on the weights.
>   Vec3 d[kMaxDegree + 1];
>   double w[kMaxDegree + 1];
>   for (std::uint32_t j = 0; j <= p; ++j) {
>     const std::size_t i = k - p + j;
>     w[j] = c.weights.empty() ? 1.0 : c.weights[i];
>     d[j] = w[j] * c.points[i];
>   }
>   for (std::uint32_t r = 1; r <= p; ++r) {
>     for (std::uint32_t j = p; j >= r; --j) {
>       const std::size_t i = k - p + j;
>       const double span = c.knots[i + p - r + 1] - c.knots[i];
>       const double a = span > 0.0 ? (t - c.knots[i]) / span : 0.0;
>       d[j] = (1.0 - a) * d[j - 1] + a * d[j];
>       w[j] = (1.0 - a) * w[j - 1] + a * w[j];
>     }
>   }
>   return w[p] != 0.0 ? d[p] / w[p] : d[p];
> }
>
> double parameter_of(const BSplineCurve& c, Vec3 p) noexcept {
>   if (!usable(c)) return 0.0;
>   const double lo = low(c);
>   const double hi = high(c);
>   const auto far = [&](double t) {
>     const Vec3 q = point_at(c, t) - p;
>     return dot(q, q);
>   };
>   // Evenly spread samples, eight or more to each stretch between knots.
>   const std::size_t spans = c.points.size() - c.degree;
>   const std::size_t n = std::min<std::size_t>(65536, 8 * spans + 16);
>   const double step = (hi - lo) / static_cast<double>(n);
>   std::vector<double> sampled(n + 1);
>   for (std::size_t i = 0; i <= n; ++i) {
>     sampled[i] = far(lo + step * static_cast<double>(i));
>   }
>   // Every sample that is no farther than its neighbours is narrowed between them, and the
>   // nearest of the results is taken, the first one when two are as near. One sample is not
>   // enough: where a closed curve starts and ends, the first and the last sample are the same
>   // point, and a point just before that place is near both and nearest only before the end.
>   std::vector<std::size_t> low_points;
>   for (std::size_t i = 0; i <= n; ++i) {
>     if (!(i > 0 && sampled[i - 1] < sampled[i]) && !(i < n && sampled[i + 1] < sampled[i])) {
>       low_points.push_back(i);
>     }
>   }
>   // Seen from the centre of an arc every sample is as near as the next: the eight nearest do.
>   if (low_points.size() > 8) {
>     std::stable_sort(low_points.begin(), low_points.end(),
>                      [&](std::size_t i, std::size_t j) { return sampled[i] < sampled[j]; });
>     low_points.resize(8);
>     std::sort(low_points.begin(), low_points.end());
>   }
>   double t = lo;
>   double d = INFINITY;
>   for (const std::size_t i : low_points) {
>     double a = std::max(lo, lo + step * (static_cast<double>(i) - 1.0));
>     double b = std::min(hi, lo + step * (static_cast<double>(i) + 1.0));
>     for (int k = 0; k < 64; ++k) {
>       const double m1 = a + (b - a) / 3;
>       const double m2 = b - (b - a) / 3;
>       if (far(m1) <= far(m2)) {
>         b = m2;
>       } else {
>         a = m1;
>       }
>     }
>     const double here = far(0.5 * (a + b));
>     if (here < d) {
>       d = here;
>       t = 0.5 * (a + b);
>     }
>   }
>   // An end of the curve wins when it is as near: a vertex at an end gets the end exactly.
>   if (far(lo) <= d) {
>     t = lo;
>     d = far(lo);
>   }
>   if (far(hi) < d) t = hi;
>   return t;
> }
>
> bool is_closed(const BSplineCurve& c) noexcept {
>   if (!usable(c)) return false;
>   const Vec3 a = point_at(c, low(c));
>   const Vec3 b = point_at(c, high(c));
>   double size = 0.0;
>   for (const Vec3& q : c.points) size = std::max(size, norm(q - a));
>   return norm(b - a) <= 1e-7 * size;
> }
>
> bool edge_polyline(const Model& m, const Edge& e, double tol, std::vector<Vec3>& out) {
>   if (e.curve >= m.curves.size() || !(tol > 0.0)) return false;
>   if (!std::isfinite(e.t0) || !std::isfinite(e.t1)) return false;
>   const Curve& c = m.curves[e.curve];
>   switch (c.kind) {
>     case CurveKind::Line:
>       out.push_back(point_at(c, e.t0));
>       out.push_back(point_at(c, e.t1));
>       return true;
>     case CurveKind::Circle:
>     case CurveKind::Ellipse: {
>       // A chord over the angle a of a circle of radius r misses it by r (1 - cos(a / 2)). An
>       // ellipse bends at most like the circle of its larger radius. No piece covers more than
>       // a twelfth of a turn, so that a circle smaller than the tolerance stays round.
>       const double r = std::max(c.params[0], c.kind == CurveKind::Ellipse ? c.params[1] : 0.0);
>       const double sweep = std::fabs(e.t1 - e.t0);
>       const double angle = tol < r ? 2.0 * std::acos(1.0 - tol / r) : kPi / 6;
>       const double wanted = std::ceil(sweep / std::min(angle, kPi / 6));
>       const int pieces = static_cast<int>(std::clamp(wanted, 1.0, double{kMaxPieces}));
>       for (int i = 0; i < pieces; ++i)
>         out.push_back(point_at(c, e.t0 + (e.t1 - e.t0) * i / pieces));
>       out.push_back(point_at(c, e.t1));
>       return true;
>     }
>     case CurveKind::BSpline:
>       if (c.spline >= m.splines.size() || !usable(m.splines[c.spline])) return false;
>       return spline_polyline(m.splines[c.spline], e, tol, out);
>     case CurveKind::Hyperbola:
>     case CurveKind::Parabola:
>       return conic_polyline(c, e, tol, out);
>     default:
>       return false;
>   }
> }
>
> namespace {
>
> // Does a cone face have its apex in it? Seen along the axis the face is a region of the plane
> // with the apex in the middle, and the apex is inside when an odd number of the face's loops go
> // around it an odd number of times. A face can hold its apex with no vertex or edge there. False
> // when an edge cannot be followed: that edge is then counted as not measured.
> bool holds_apex(const Model& m, const Face& face, const Surface& s, double chord_tolerance) {
>   bool inside = false;
>   std::vector<Vec3> pts;
>   for (const Loop& loop : face.loops) {
>     pts.clear();
>     for (const CoEdge& ce : loop.coedges) {
>       if (ce.edge >= m.edges.size()) return false;
>       const auto first = static_cast<std::ptrdiff_t>(pts.size());
>       if (!edge_polyline(m, m.edges[ce.edge], chord_tolerance, pts)) return false;
>       if (ce.reversed) std::reverse(pts.begin() + first, pts.end());
>     }
>     double turn = 0.0;
>     for (std::size_t i = 0; i < pts.size(); ++i) {
>       const Vec3 a = to_local(s.frame, pts[i]);
>       const Vec3 b = to_local(s.frame, pts[(i + 1) % pts.size()]);
>       turn += std::atan2(a.x * b.y - a.y * b.x, a.x * b.x + a.y * b.y);
>     }
>     if (std::lround(turn / (2.0 * kPi)) % 2 != 0) inside = !inside;
>   }
>   return inside;
> }
>
> }  // namespace
>
> Reach reach_of(const Model& m, const Solid& s, double chord_tolerance) {
>   Reach out;
>   std::vector<std::uint32_t> edges;
>   for (const Shell& shell : s.shells) {
>     for (std::uint32_t fi : shell.faces) {
>       if (fi >= m.faces.size()) continue;
>       const Face& face = m.faces[fi];
>       const SurfaceKind kind = face.surface < m.surfaces.size() ? m.surfaces[face.surface].kind
>                                                                 : SurfaceKind::Unsupported;
>       if (kind != SurfaceKind::Plane && kind != SurfaceKind::Cylinder &&
>           kind != SurfaceKind::Cone) {
>         ++out.faces_beyond_edges;
>       }
>       // Plane, cylinder and cone faces stay within the hull of their edges, with one exception:
>       // the tip of a cone that is in the face.
>       if (kind == SurfaceKind::Cone) {
>         const Surface& cone = m.surfaces[face.surface];
>         const Vec3 apex =
>             cone.frame.origin - (cone.params[0] / std::tan(cone.params[1])) * cone.frame.z;
>         if (is_finite(apex) && holds_apex(m, face, cone, chord_tolerance)) {
>           out.points.push_back(apex);
>         }
>       }
>       for (const Loop& loop : face.loops) {
>         if (loop.coedges.empty() && loop.vertex < m.vertices.size()) {
>           out.points.push_back(m.vertices[loop.vertex].point);
>         }
>         for (const CoEdge& ce : loop.coedges) {
>           if (ce.edge < m.edges.size()) edges.push_back(ce.edge);
>         }
>       }
>     }
>   }
>   // Each edge once, however many faces use it.
>   std::sort(edges.begin(), edges.end());
>   edges.erase(std::unique(edges.begin(), edges.end()), edges.end());
>   for (std::uint32_t ei : edges) {
>     const Edge& e = m.edges[ei];
>     if (e.v0 < m.vertices.size()) out.points.push_back(m.vertices[e.v0].point);
>     if (e.v1 < m.vertices.size()) out.points.push_back(m.vertices[e.v1].point);
>     const CurveKind kind =
>         e.curve < m.curves.size() ? m.curves[e.curve].kind : CurveKind::Unsupported;
>     const bool finite = std::isfinite(e.t0) && std::isfinite(e.t1);
>     if (finite && (kind == CurveKind::Circle || kind == CurveKind::Ellipse)) {
>       const Curve& c = m.curves[e.curve];
>       out.arcs.push_back({c.frame, c.params[0],
>                           kind == CurveKind::Circle ? c.params[0] : c.params[1], e.t0, e.t1});
>     } else if (!edge_polyline(m, e, chord_tolerance, out.points)) {
>       ++out.edges_not_measured;
>     }
>   }
>   return out;
> }
>
> Extent extent_of(const Reach& r, const Transform& placement) {
>   Extent out;
>   out.faces_beyond_edges = r.faces_beyond_edges;
>   out.edges_not_measured = r.edges_not_measured;
>   for (const Vec3& p : r.points) grow(out, to_world(placement, p));
>   for (const Reach::Arc& arc : r.arcs) {
>     const Frame3 f = compose(placement, arc.frame);
>     const auto at = [&](double t) {
>       return f.origin + (arc.a * std::cos(t)) * f.x + (arc.b * std::sin(t)) * f.y;
>     };
>     grow(out, at(arc.t0));
>     grow(out, at(arc.t1));
>     // Along each coordinate the curve is furthest out where its derivative there is zero, at
>     // one parameter and half a turn on. Those that the edge covers count.
>     const double lo = std::min(arc.t0, arc.t1);
>     const double hi = std::max(arc.t0, arc.t1);
>     const double along_x[3] = {f.x.x, f.x.y, f.x.z};
>     const double along_y[3] = {f.y.x, f.y.y, f.y.z};
>     for (int axis = 0; axis < 3; ++axis) {
>       const double peak = std::atan2(arc.b * along_y[axis], arc.a * along_x[axis]);
>       for (const double t : {peak, peak + kPi}) {
>         const double inside = t - 2.0 * kPi * std::floor((t - lo) / (2.0 * kPi));
>         if (inside <= hi) grow(out, at(inside));
>       }
>     }
>   }
>   return out;
> }
>
> Extent extent_of(const Model& m, const Solid& s, double chord_tolerance) {
>   return extent_of(reach_of(m, s, chord_tolerance), Transform{});
> }
>
> void merge(Extent& into, const Extent& other) {
>   if (other.valid) {
>     grow(into, other.min);
>     grow(into, other.max);
>   }
>   into.faces_beyond_edges += other.faces_beyond_edges;
>   into.edges_not_measured += other.edges_not_measured;
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[E9 the parameter of a vertex on a closed B-spline curve is searched from every low point of a coarse sampling, not from the first; found by a public regression file (31 points with the wrong side)]] - `rationale_for` [INFERRED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brepcheck.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[conic_polyline()]] - `contains` [EXTRACTED]
- [[cut()]] - `contains` [EXTRACTED]
- [[distance_to_chord()]] - `contains` [EXTRACTED]
- [[edge_polyline()]] - `contains` [EXTRACTED]
- [[extent_of()]] - `contains` [EXTRACTED]
- [[grow()_2]] - `contains` [EXTRACTED]
- [[high()]] - `contains` [EXTRACTED]
- [[holds_apex()]] - `contains` [EXTRACTED]
- [[is_closed()]] - `contains` [EXTRACTED]
- [[low()]] - `contains` [EXTRACTED]
- [[merge()_1]] - `contains` [EXTRACTED]
- [[parameter_of()_1]] - `contains` [EXTRACTED]
- [[point_at()_2]] - `contains` [EXTRACTED]
- [[point_on()]] - `contains` [EXTRACTED]
- [[reach_of()_1]] - `contains` [EXTRACTED]
- [[spline_polyline()]] - `contains` [EXTRACTED]
- [[steps_along()]] - `contains` [EXTRACTED]
- [[stretch()]] - `contains` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[usable()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173