---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Community 144"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_144
---

# spline_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/spline_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp) · 976 lines

Recent commits:

- 2026-12-06 · `8802062b1` · brep: find a vertex on a closed B-spline curve from every low point, not the first
- 2026-12-06 · `4be2b1e89` · step, brep: read hyperbolas and parabolas, read B-spline edge curves as known geometry
- 2026-12-03 · `2e072c142` · P1: B-spline edge curves read as data, edges as polylines, extents

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// B-spline curves as data, edges as polylines, and how far a model reaches: what the edge view
// and the bounding box of `fg inspect` rest on (docs/COST_PLAN.md, step 1). B-spline curves are
// read for drawing and measuring only. Evaluating them exactly is P5.
```

> [!abstract]- Full source (976 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // B-spline curves as data, edges as polylines, and how far a model reaches: what the edge view
> // and the bounding box of `fg inspect` rest on (docs/COST_PLAN.md, step 1). B-spline curves are
> // read for drawing and measuring only. Evaluating them exactly is P5.
> #include <algorithm>
> #include <cmath>
> #include <cstdint>
> #include <cstdio>
> #include <fstream>
> #include <sstream>
> #include <string>
> #include <vector>
>
> #include <gtest/gtest.h>
>
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/brep/tessellate.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/io/importer.h"
> #include "fieldgeom/step/reader.h"
>
> namespace {
>
> using fg::Vec3;
> using fg::brep::BSplineCurve;
> using fg::brep::kNoIndex;
>
> constexpr double kPi = 3.14159265358979323846;
> const double kRootHalf = std::sqrt(0.5);
>
> // --- curves with a known shape -------------------------------------------------------------------
>
> // A whole circle as a rational curve of degree 2: nine control points on the square around it.
> // It starts `start` quarter turns from the x direction and runs towards y.
> BSplineCurve circle(Vec3 centre, Vec3 x, Vec3 y, double r, int start) {
>   static const int kDir[8][2] = {{1, 0},  {1, 1},   {0, 1},  {-1, 1},
>                                  {-1, 0}, {-1, -1}, {0, -1}, {1, -1}};
>   BSplineCurve c;
>   c.degree = 2;
>   for (int i = 0; i <= 8; ++i) {
>     const int* d = kDir[(i + 2 * start) % 8];
>     c.points.push_back(centre + (r * d[0]) * x + (r * d[1]) * y);
>     c.weights.push_back(i % 2 == 1 ? kRootHalf : 1.0);
>   }
>   c.knots = {0.0, 0.0, 0.0, 0.25, 0.25, 0.5, 0.5, 0.75, 0.75, 1.0, 1.0, 1.0};
>   return c;
> }
>
> // A quarter of that circle, from the x direction to the y direction.
> BSplineCurve quarter(Vec3 centre, Vec3 x, Vec3 y, double r) {
>   BSplineCurve c;
>   c.degree = 2;
>   c.points = {centre + r * x, centre + r * x + r * y, centre + r * y};
>   c.weights = {1.0, kRootHalf, 1.0};
>   c.knots = {0.0, 0.0, 0.0, 1.0, 1.0, 1.0};
>   return c;
> }
>
> BSplineCurve cubic(bool rational) {
>   BSplineCurve c;
>   c.degree = 3;
>   c.points = {{0, 0, 0}, {5, 12, 1}, {14, -6, 3}, {22, 9, -2}, {31, 2, 4}, {40, -7, 0}, {48, 3, 2}};
>   c.knots = {0.0, 0.0, 0.0, 0.0, 1.0, 2.5, 2.5, 4.0, 4.0, 4.0, 4.0};
>   if (rational) c.weights = {1.0, 0.5, 2.0, 1.25, 0.75, 3.0, 1.0};
>   return c;
> }
>
> // Knots at equal distances and none repeated: the curve does not reach its end control points.
> BSplineCurve uniform() {
>   BSplineCurve c;
>   c.degree = 2;
>   c.points = {{-5, -5, 0}, {5, 5, 0}, {35, 5, 0}, {45, -5, 0}};
>   c.knots = {-2.0, -1.0, 0.0, 1.0, 2.0, 3.0, 4.0};
>   return c;
> }
>
> double low(const BSplineCurve& c) { return c.knots[c.degree]; }
> double high(const BSplineCurve& c) { return c.knots[c.points.size()]; }
>
> // The basis function of control point i and degree p, by its recursive definition.
> double basis(const std::vector<double>& u, std::size_t i, std::uint32_t p, double t) {
>   if (p == 0) return u[i] <= t && t < u[i + 1] ? 1.0 : 0.0;
>   double v = 0.0;
>   if (u[i + p] > u[i]) v += (t - u[i]) / (u[i + p] - u[i]) * basis(u, i, p - 1, t);
>   if (u[i + p + 1] > u[i + 1]) {
>     v += (u[i + p + 1] - t) / (u[i + p + 1] - u[i + 1]) * basis(u, i + 1, p - 1, t);
>   }
>   return v;
> }
>
> Vec3 by_definition(const BSplineCurve& c, double t) {
>   // The definition covers the half-open spans: the curve's last parameter is approached from
>   // below.
>   if (t >= high(c)) t = std::nextafter(high(c), low(c));
>   Vec3 sum;
>   double weight = 0.0;
>   for (std::size_t i = 0; i < c.points.size(); ++i) {
>     const double b = basis(c.knots, i, c.degree, t) * (c.weights.empty() ? 1.0 : c.weights[i]);
>     sum = sum + b * c.points[i];
>     weight += b;
>   }
>   return sum / weight;
> }
>
> double distance_to_segment(Vec3 p, Vec3 a, Vec3 b) {
>   const Vec3 d = b - a;
>   const double len2 = dot(d, d);
>   const double s = len2 > 0.0 ? std::clamp(dot(p - a, d) / len2, 0.0, 1.0) : 0.0;
>   return norm(p - (a + s * d));
> }
>
> double distance_to_polyline(Vec3 p, const std::vector<Vec3>& line) {
>   double best = INFINITY;
>   for (std::size_t i = 0; i + 1 < line.size(); ++i) {
>     best = std::min(best, distance_to_segment(p, line[i], line[i + 1]));
>   }
>   return best;
> }
>
> double length_of(const std::vector<Vec3>& line) {
>   double sum = 0.0;
>   for (std::size_t i = 0; i + 1 < line.size(); ++i) sum += norm(line[i + 1] - line[i]);
>   return sum;
> }
>
> // A model that holds one curve and one edge on it.
> fg::brep::Model one_edge(const fg::brep::Curve& c, double t0, double t1) {
>   fg::brep::Model m;
>   m.curves.push_back(c);
>   fg::brep::Edge e;
>   e.curve = 0;
>   e.t0 = t0;
>   e.t1 = t1;
>   e.same_sense = t1 >= t0;
>   m.edges.push_back(e);
>   return m;
> }
>
> fg::brep::Model one_spline_edge(const BSplineCurve& s, double t0, double t1) {
>   fg::brep::Curve c;
>   c.kind = fg::brep::CurveKind::BSpline;
>   c.spline = 0;
>   fg::brep::Model m = one_edge(c, t0, t1);
>   m.splines.push_back(s);
>   return m;
> }
>
> // --- evaluation ----------------------------------------------------------------------------------
>
> TEST(Spline, ARationalCurveOfDegreeTwoIsAnExactQuarterCircle) {
>   const Vec3 centre{3.0, -2.0, 5.0};
>   const BSplineCurve c = quarter(centre, {1, 0, 0}, {0, 1, 0}, 20.0);
>   EXPECT_EQ(fg::brep::point_at(c, 0.0), (Vec3{23.0, -2.0, 5.0}));
>   EXPECT_EQ(fg::brep::point_at(c, 1.0), (Vec3{3.0, 18.0, 5.0}));
>   for (int i = 0; i <= 64; ++i) {
>     const Vec3 p = fg::brep::point_at(c, i / 64.0);
>     EXPECT_NEAR(norm(p - centre), 20.0, 1e-13) << i;
>     EXPECT_NEAR(p.z, 5.0, 1e-14);
>   }
>   const Vec3 mid = fg::brep::point_at(c, 0.5);
>   EXPECT_NEAR(mid.x, 3.0 + 20.0 * kRootHalf, 1e-14);
>   EXPECT_NEAR(mid.y, -2.0 + 20.0 * kRootHalf, 1e-14);
>   // Outside its range the curve stays at its ends.
>   EXPECT_EQ(fg::brep::point_at(c, -3.0), fg::brep::point_at(c, 0.0));
>   EXPECT_EQ(fg::brep::point_at(c, 7.0), fg::brep::point_at(c, 1.0));
> }
>
> TEST(Spline, EvaluationAgreesWithTheDefinitionOfTheBasisFunctions) {
>   const BSplineCurve curves[] = {cubic(false), cubic(true), uniform(),
>                                  circle({1, 2, 3}, {0, 1, 0}, {0, 0, 1}, 7.5, 3)};
>   for (const BSplineCurve& c : curves) {
>     for (int i = 0; i <= 400; ++i) {
>       const double t = low(c) + (high(c) - low(c)) * i / 400.0;
>       const Vec3 got = fg::brep::point_at(c, t);
>       const Vec3 want = by_definition(c, t);
>       EXPECT_LE(norm(got - want), 1e-12) << "degree " << c.degree << ", t = " << t;
>     }
>   }
>   // A uniform curve of degree 2 starts and ends halfway between two control points.
>   EXPECT_LE(norm(fg::brep::point_at(uniform(), 0.0) - Vec3{0, 0, 0}), 1e-15);
>   EXPECT_LE(norm(fg::brep::point_at(uniform(), 2.0) - Vec3{40, 0, 0}), 1e-14);
> }
>
> TEST(Spline, ACurveWhoseDataDoNotFitTogetherGivesTheOriginAndIsNotDrawn) {
>   BSplineCurve c = cubic(false);
>   c.knots.pop_back();
>   EXPECT_EQ(fg::brep::point_at(c, 1.0), Vec3{});
>   EXPECT_EQ(fg::brep::parameter_of(c, {1, 2, 3}), 0.0);
>   EXPECT_FALSE(fg::brep::is_closed(c));
>   std::vector<Vec3> line;
>   const fg::brep::Model m = one_spline_edge(c, 0.0, 4.0);
>   EXPECT_FALSE(fg::brep::edge_polyline(m, m.edges[0], 0.01, line));
>   EXPECT_TRUE(line.empty());
> }
>
> TEST(Spline, ParameterOfFindsTheNearestPointAndTheEndsExactly) {
>   const BSplineCurve curves[] = {cubic(false), cubic(true), uniform()};
>   for (const BSplineCurve& c : curves) {
>     const double range = high(c) - low(c);
>     for (int i = 0; i <= 37; ++i) {
>       const double t = low(c) + range * i / 37.0;
>       EXPECT_NEAR(fg::brep::parameter_of(c, fg::brep::point_at(c, t)), t, 1e-9 * range)
>           << "degree " << c.degree << ", t = " << t;
>     }
>     EXPECT_EQ(fg::brep::parameter_of(c, fg::brep::point_at(c, low(c))), low(c));
>     EXPECT_EQ(fg::brep::parameter_of(c, fg::brep::point_at(c, high(c))), high(c));
>   }
>   // A point beside the curve: the foot of the perpendicular.
>   const BSplineCurve q = quarter({0, 0, 0}, {1, 0, 0}, {0, 1, 0}, 20.0);
>   const double t = fg::brep::parameter_of(q, {30.0, 30.0, 4.0});
>   EXPECT_LE(norm(fg::brep::point_at(q, t) - Vec3{20.0 * kRootHalf, 20.0 * kRootHalf, 0.0}), 1e-6);
>   // On a closed curve the point where it starts and ends is its first parameter.
>   const BSplineCurve whole = circle({0, 0, 0}, {1, 0, 0}, {0, 1, 0}, 10.0, 0);
>   EXPECT_EQ(fg::brep::parameter_of(whole, {10.0, 0.0, 0.0}), 0.0);
>   // A point of a closed curve just before that place is near the curve's start and nearest
>   // just before its end. (A file with a vertex there had both its edges read as the whole curve.)
>   for (const double back : {1e-3, 1e-5, 1e-8}) {
>     const double before = high(whole) - back;
>     EXPECT_NEAR(fg::brep::parameter_of(whole, fg::brep::point_at(whole, before)), before, 1e-9)
>         << back;
>     EXPECT_NEAR(fg::brep::parameter_of(whole, fg::brep::point_at(whole, low(whole) + back)),
>                 low(whole) + back, 1e-9)
>         << back;
>   }
> }
>
> TEST(Spline, ClosedMeansThatTheCurveEndsWhereItStarts) {
>   EXPECT_TRUE(fg::brep::is_closed(circle({4, 5, 6}, {1, 0, 0}, {0, 0, 1}, 12.0, 1)));
>   EXPECT_FALSE(fg::brep::is_closed(quarter({4, 5, 6}, {1, 0, 0}, {0, 0, 1}, 12.0)));
>   EXPECT_FALSE(fg::brep::is_closed(cubic(true)));
> }
>
> // --- polylines -----------------------------------------------------------------------------------
>
> TEST(Polyline, ALineEdgeIsItsTwoEnds) {
>   fg::brep::Curve c;
>   c.kind = fg::brep::CurveKind::Line;
>   c.frame.origin = {1, 2, 3};
>   c.frame.x = {0, 0, 1};
>   const fg::brep::Model m = one_edge(c, 4.0, -6.0);
>   std::vector<Vec3> line{{9, 9, 9}};  // what is there already stays
>   ASSERT_TRUE(fg::brep::edge_polyline(m, m.edges[0], 0.01, line));
>   ASSERT_EQ(line.size(), 3u);
>   EXPECT_EQ(line[1], (Vec3{1, 2, 7}));
>   EXPECT_EQ(line[2], (Vec3{1, 2, -3}));
> }
>
> TEST(Polyline, ACircleOrEllipseEdgeStaysWithinTheChordTolerance) {
>   struct Case {
>     fg::brep::CurveKind kind;
>     double a, b, t0, t1, tolerance;
>   };
>   const Case cases[] = {
>       {fg::brep::CurveKind::Circle, 25.0, 25.0, 0.3, 4.3, 0.01},
>       {fg::brep::CurveKind::Circle, 25.0, 25.0, 2.0, 2.0 - 2.0 * kPi, 0.001},  // closed, downwards
>       {fg::brep::CurveKind::Circle, 0.004, 0.004, 0.0, 2.0 * kPi, 0.01},       // smaller than it
>       {fg::brep::CurveKind::Circle, 4000.0, 4000.0, -1.0, 1.0, 0.0005},
>       {fg::brep::CurveKind::Ellipse, 30.0, 10.0, -2.5, 1.0, 0.01},
>       {fg::brep::CurveKind::Ellipse, 3.0, 45.0, 1.0, 1.0 + 2.0 * kPi, 0.002},
>   };
>   for (const Case& k : cases) {
>     fg::brep::Curve c;
>     c.kind = k.kind;
>     c.frame.origin = {5, -3, 2};
>     c.frame.x = {0, 1, 0};
>     c.frame.y = {0, 0, 1};
>     c.frame.z = {1, 0, 0};
>     c.params = {k.a, k.b};
>     const fg::brep::Model m = one_edge(c, k.t0, k.t1);
>     std::vector<Vec3> line;
>     ASSERT_TRUE(fg::brep::edge_polyline(m, m.edges[0], k.tolerance, line));
>     ASSERT_GE(line.size(), 2u);
>     ASSERT_LE(line.size(), 4096u);
>     EXPECT_EQ(line.front(), fg::brep::point_at(c, k.t0));
>     EXPECT_EQ(line.back(), fg::brep::point_at(c, k.t1));
>     // The pieces cover equal steps of the parameter. Each is compared with the curve inside it.
>     const std::size_t pieces = line.size() - 1;
>     double worst = 0.0;
>     for (std::size_t i = 0; i < pieces; ++i) {
>       for (int j = 1; j < 16; ++j) {
>         const double t = k.t0 + (k.t1 - k.t0) * (static_cast<double>(i) + j / 16.0) /
>                                     static_cast<double>(pieces);
>         const Vec3 p = fg::brep::point_at(c, t);
>         worst = std::max(worst, distance_to_segment(p, line[i], line[i + 1]));
>       }
>     }
>     EXPECT_LE(worst, k.tolerance) << "radii " << k.a << ", " << k.b;
>     // A whole turn is drawn with at least twelve pieces, however small the circle.
>     if (std::fabs(k.t1 - k.t0) > 6.0) EXPECT_GE(line.size(), 13u);
>   }
> }
>
> TEST(Polyline, ASplineEdgeStaysWithinTheChordTolerance) {
>   // On circles the true error is known.
>   for (const double tolerance : {0.5, 0.01, 0.0002}) {
>     const Vec3 centre{20.0, 10.5, 12.7};
>     const double r = 20.0 * std::sqrt(2.0);
>     const fg::brep::Model m = one_spline_edge(
>         quarter(centre, {kRootHalf, kRootHalf, 0}, {-kRootHalf, kRootHalf, 0}, r), 0.0, 1.0);
>     std::vector<Vec3> line;
>     ASSERT_TRUE(fg::brep::edge_polyline(m, m.edges[0], tolerance, line));
>     ASSERT_GE(line.size(), 3u);
>     EXPECT_LE(norm(line.front() - Vec3{40.0, 30.5, 12.7}), 1e-13);
>     EXPECT_LE(norm(line.back() - Vec3{0.0, 30.5, 12.7}), 1e-13);
>     for (std::size_t i = 0; i + 1 < line.size(); ++i) {
>       EXPECT_NEAR(norm(line[i] - centre), r, 1e-12);
>       const double half_chord = 0.5 * norm(line[i + 1] - line[i]);
>       EXPECT_LE(r - std::sqrt(r * r - half_chord * half_chord), tolerance) << "piece " << i;
>     }
>   }
>   // On other curves it is measured against a far finer sampling.
>   for (const BSplineCurve& c : {cubic(false), cubic(true), uniform()}) {
>     const fg::brep::Model m = one_spline_edge(c, low(c), high(c));
>     std::vector<Vec3> line;
>     ASSERT_TRUE(fg::brep::edge_polyline(m, m.edges[0], 0.01, line));
>     EXPECT_EQ(line.front(), fg::brep::point_at(c, low(c)));
>     EXPECT_EQ(line.back(), fg::brep::point_at(c, high(c)));
>     double worst = 0.0;
>     for (int i = 0; i <= 4000; ++i) {
>       const Vec3 p = fg::brep::point_at(c, low(c) + (high(c) - low(c)) * i / 4000.0);
>       worst = std::max(worst, distance_to_polyline(p, line));
>     }
>     EXPECT_LE(worst, 0.01) << "degree " << c.degree;
>     EXPECT_LE(line.size(), 400u) << "degree " << c.degree;  // and not far finer than needed
>   }
> }
>
> TEST(Polyline, AnEdgeRunsFromItsFirstParameterToItsSecondAlsoDownwardsAndInside) {
>   const BSplineCurve c = cubic(true);
>   const fg::brep::Model up = one_spline_edge(c, 0.5, 3.25);
>   const fg::brep::Model down = one_spline_edge(c, 3.25, 0.5);
>   std::vector<Vec3> a;
>   std::vector<Vec3> b;
>   ASSERT_TRUE(fg::brep::edge_polyline(up, up.edges[0], 0.01, a));
>   ASSERT_TRUE(fg::brep::edge_polyline(down, down.edges[0], 0.01, b));
>   EXPECT_EQ(a.front(), fg::brep::point_at(c, 0.5));
>   EXPECT_EQ(a.back(), fg::brep::point_at(c, 3.25));
>   ASSERT_EQ(a.size(), b.size());
>   for (std::size_t i = 0; i < a.size(); ++i) EXPECT_EQ(a[i], b[b.size() - 1 - i]) << i;
>   // An edge of no length is still two points.
>   const fg::brep::Model none = one_spline_edge(c, 1.5, 1.5);
>   std::vector<Vec3> p;
>   ASSERT_TRUE(fg::brep::edge_polyline(none, none.edges[0], 0.01, p));
>   ASSERT_EQ(p.size(), 2u);
>   EXPECT_EQ(p[0], p[1]);
> }
>
> TEST(Polyline, AnEdgeOverTheStartOfAClosedCurveGoesAround) {
>   const double r = 10.0;
>   const BSplineCurve c = circle({0, 0, 0}, {1, 0, 0}, {0, 1, 0}, r, 0);
>   struct Case {
>     double t0, t1, length;
>     Vec3 through;
>   };
>   const Case cases[] = {
>       {0.75, 1.25, kPi * r, {r, 0, 0}},        // upwards over the start
>       {0.25, -0.25, kPi * r, {r, 0, 0}},       // downwards over the start
>       {0.5, 1.5, 2.0 * kPi * r, {r, 0, 0}},    // a closed edge that starts halfway
>       {0.5, -0.5, 2.0 * kPi * r, {0, r, 0}},   // the same, downwards
>       {0.0, 1.0, 2.0 * kPi * r, {-r, 0, 0}},   // a closed edge that starts where the curve does
>       {0.0, -1.0, 2.0 * kPi * r, {0, -r, 0}},  // the same, downwards
>   };
>   for (const Case& k : cases) {
>     const fg::brep::Model m = one_spline_edge(c, k.t0, k.t1);
>     std::vector<Vec3> line;
>     ASSERT_TRUE(fg::brep::edge_polyline(m, m.edges[0], 0.001, line));
>     const double wrap0 = k.t0 - std::floor(k.t0);
>     const double wrap1 = k.t1 - std::floor(k.t1);
>     EXPECT_LE(norm(line.front() - fg::brep::point_at(c, wrap0)), 1e-12) << k.t0 << " to " << k.t1;
>     EXPECT_LE(norm(line.back() - fg::brep::point_at(c, wrap1)), 1e-12) << k.t0 << " to " << k.t1;
>     for (const Vec3& p : line) EXPECT_NEAR(norm(p), r, 1e-12);
>     // A polyline inside a circle is shorter than the arc, by little at this tolerance.
>     EXPECT_LE(length_of(line), k.length) << k.t0 << " to " << k.t1;
>     EXPECT_GE(length_of(line), k.length - 0.01) << k.t0 << " to " << k.t1;
>     EXPECT_LE(distance_to_polyline(k.through, line), 0.001) << k.t0 << " to " << k.t1;
>   }
> }
>
> TEST(Polyline, AnEdgeWithoutACurveThatCanBeEvaluatedIsNotDrawn) {
>   fg::brep::Curve c;
>   c.kind = fg::brep::CurveKind::BSpline;  // recognized, and its data could not be read
>   fg::brep::Model m = one_edge(c, 0.0, 1.0);
>   std::vector<Vec3> line;
>   EXPECT_FALSE(fg::brep::edge_polyline(m, m.edges[0], 0.01, line));
>   m.curves[0].kind = fg::brep::CurveKind::Unsupported;
>   EXPECT_FALSE(fg::brep::edge_polyline(m, m.edges[0], 0.01, line));
>   m.edges[0].curve = kNoIndex;
>   EXPECT_FALSE(fg::brep::edge_polyline(m, m.edges[0], 0.01, line));
>   // Numbers that are not finite never reach a polyline.
>   BSplineCurve wild = cubic(false);
>   wild.points[3].y = INFINITY;
>   const fg::brep::Model w = one_spline_edge(wild, 0.0, 4.0);
>   EXPECT_FALSE(fg::brep::edge_polyline(w, w.edges[0], 0.01, line));
>   // A tolerance must be a positive number.
>   const fg::brep::Model good = one_spline_edge(cubic(false), 0.0, 4.0);
>   EXPECT_FALSE(fg::brep::edge_polyline(good, good.edges[0], 0.0, line));
>   EXPECT_FALSE(fg::brep::edge_polyline(good, good.edges[0], NAN, line));
>   EXPECT_TRUE(line.empty());
> }
>
> // --- files ---------------------------------------------------------------------------------------
>
> std::string read_file(const std::string& name) {
>   std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/step/" + name, std::ios::binary);
>   EXPECT_TRUE(in.good()) << name;
>   std::ostringstream text;
>   text << in.rdbuf();
>   return text.str();
> }
>
> fg::io::ImportResult import_text(const std::string& text) {
>   return fg::step::read(text, "variant.stp", fg::null_job_context());
> }
>
> std::uint64_t count_at(const fg::io::ImportResult& r, const std::string& code, std::uint64_t id) {
>   std::uint64_t n = 0;
>   for (const fg::Diagnostic& d : r.diagnostics.items()) {
>     if (d.code == code && d.entity_id == id) ++n;
>   }
>   return n;
> }
>
> std::string all_diagnostics(const fg::io::ImportResult& r) {
>   std::string out;
>   for (const fg::Diagnostic& d : r.diagnostics.items()) {
>     if (d.severity == fg::Severity::Info) continue;
>     out += "\n  " + d.code + " #" + std::to_string(d.entity_id) + ": " + d.message;
>   }
>   return out;
> }
>
> void replace_all(std::string& text, const std::string& what, const std::string& with) {
>   for (std::size_t at = text.find(what); at != std::string::npos;
>        at = text.find(what, at + with.size())) {
>     text.replace(at, what.size(), with);
>   }
> }
>
> // The generated box whose first edge, from (0, 0, 0) to (40, 0, 0), lies on a B-spline curve of
> // degree 1, and the means to write another curve in that curve's place.
> struct Box {
>   std::string text;
>   std::uint64_t curve = 0;  // the id of that curve
>   std::string a, b;         // the ids of the points at the edge's two ends
>
>   Box() {
>     text = read_file("box_bspline.stp");
>     const std::string key = "=B_SPLINE_CURVE_WITH_KNOTS('',1,(#";
>     const std::size_t at = text.find(key);
>     EXPECT_NE(at, std::string::npos);
>     if (at == std::string::npos) return;
>     const std::size_t hash = text.rfind('#', at);
>     curve = std::stoull(text.substr(hash + 1, at - hash - 1));
>     const std::size_t first = at + key.size();
>     const std::size_t comma = text.find(",#", first);
>     const std::size_t close = text.find(')', comma);
>     a = text.substr(first, comma - first);
>     b = text.substr(comma + 2, close - comma - 2);
>   }
>
>   // The file with `written` as that curve ("{A}" and "{B}" stand for the two end points) and
>   // with `extra` instances added.
>   std::string with(std::string written, const std::string& extra, bool same_sense = true) const {
>     replace_all(written, "{A}", "#" + a);
>     replace_all(written, "{B}", "#" + b);
>     std::string t = text;
>     const std::string start = "\n#" + std::to_string(curve) + "=";
>     const std::size_t at = t.find(start);
>     const std::size_t end = t.find(';', at);
>     t.replace(at + start.size(), end - at - start.size(), written);
>     if (!same_sense) {
>       const std::string use = ",#" + std::to_string(curve) + ",.T.)";
>       const std::size_t e = t.find(use);
>       EXPECT_NE(e, std::string::npos);
>       if (e != std::string::npos) t[e + use.size() - 3] = 'F';
>     }
>     t.insert(t.rfind("ENDSEC;"), extra);
>     return t;
>   }
> };
>
> struct Found {
>   const fg::brep::Model* model = nullptr;
>   const fg::brep::Curve* curve = nullptr;
>   const fg::brep::Edge* edge = nullptr;
> };
>
> Found find_curve(const fg::io::ImportResult& r, std::uint64_t id) {
>   Found f;
>   if (r.parts.size() != 1) return f;
>   f.model = &r.parts[0].model;
>   for (std::size_t i = 0; i < f.model->curves.size(); ++i) {
>     if (f.model->curves[i].source.entity_id != id) continue;
>     f.curve = &f.model->curves[i];
>     for (const fg::brep::Edge& e : f.model->edges) {
>       if (e.curve == i) f.edge = &e;
>     }
>   }
>   return f;
> }
>
> const char* const kPoints =
>     "#9001=CARTESIAN_POINT('',(10.,-5.,0.));\n#9002=CARTESIAN_POINT('',(20.,-8.,3.));\n"
>     "#9003=CARTESIAN_POINT('',(30.,-5.,0.));\n#9004=CARTESIAN_POINT('',(-5.,-5.,0.));\n"
>     "#9005=CARTESIAN_POINT('',(5.,5.,0.));\n#9006=CARTESIAN_POINT('',(35.,5.,0.));\n"
>     "#9007=CARTESIAN_POINT('',(45.,-5.,0.));\n#9008=CARTESIAN_POINT('',(-10.,0.,0.));\n"
>     "#9009=CARTESIAN_POINT('',(50.,0.,0.));\n"
>     // The square around the circle of radius 20 about (20, 0, 0), from its top towards -x.
>     "#9011=CARTESIAN_POINT('',(20.,20.,0.));\n#9012=CARTESIAN_POINT('',(0.,20.,0.));\n"
>     "#9013=CARTESIAN_POINT('',(0.,-20.,0.));\n#9014=CARTESIAN_POINT('',(20.,-20.,0.));\n"
>     "#9015=CARTESIAN_POINT('',(40.,-20.,0.));\n#9016=CARTESIAN_POINT('',(40.,20.,0.));\n"
>     "#9020=DIRECTION('',(1.,0.,0.));\n";
>
> const Vec3 kA{0, 0, 0};
> const Vec3 kB{40, 0, 0};
> const Vec3 kP1{10, -5, 0};
> const Vec3 kP2{20, -8, 3};
> const Vec3 kP3{30, -5, 0};
>
> const char* const kCircleCurve =
>     "(BOUNDED_CURVE()B_SPLINE_CURVE(2,(#9011,#9012,{A},#9013,#9014,#9015,{B},#9016,#9011),"
>     ".CIRCULAR_ARC.,.T.,.F.)B_SPLINE_CURVE_WITH_KNOTS((3,2,2,2,3),(0.,0.25,0.5,0.75,1.),"
>     ".UNSPECIFIED.)CURVE()GEOMETRIC_REPRESENTATION_ITEM()RATIONAL_B_SPLINE_CURVE((1.,"
>     "0.7071067811865476,1.,0.7071067811865476,1.,0.7071067811865476,1.,0.7071067811865476,1.))"
>     "REPRESENTATION_ITEM(''))";
>
> struct Form {
>   const char* name;
>   const char* written;
>   bool same_sense;
>   std::uint32_t degree;
>   std::vector<Vec3> points;
>   std::vector<double> weights;
>   std::vector<double> knots;
>   double t0, t1;
> };
>
> TEST(SplineReader, EveryFormOfABSplineCurveIsReadAsItIsWritten) {
>   const Box box;
>   const double w = 0.7071067811865476;
>   const std::vector<Vec3> ring = {{20, 20, 0},  {0, 20, 0}, kA,          {0, -20, 0}, {20, -20, 0},
>                                   {40, -20, 0}, kB,         {40, 20, 0}, {20, 20, 0}};
>   const Form forms[] = {
>       {"a curve of one Bezier piece",
>        "BEZIER_CURVE('',3,({A},#9001,#9003,{B}),.UNSPECIFIED.,.F.,.F.)",
>        true,
>        3,
>        {kA, kP1, kP3, kB},
>        {},
>        {0, 0, 0, 0, 1, 1, 1, 1},
>        0.0,
>        1.0},
>       {"a curve of two Bezier pieces",
>        "BEZIER_CURVE('',2,({A},#9001,#9002,#9003,{B}),.UNSPECIFIED.,.F.,.F.)",
>        true,
>        2,
>        {kA, kP1, kP2, kP3, kB},
>        {},
>        {0, 0, 0, 1, 1, 2, 2, 2},
>        0.0,
>        2.0},
>       {"a quasi-uniform curve",
>        "QUASI_UNIFORM_CURVE('',2,({A},#9001,#9002,#9003,{B}),.UNSPECIFIED.,.F.,.F.)",
>        true,
>        2,
>        {kA, kP1, kP2, kP3, kB},
>        {},
>        {0, 0, 0, 1, 2, 3, 3, 3},
>        0.0,
>        3.0},
>       {"a uniform curve",
>        "UNIFORM_CURVE('',2,(#9004,#9005,#9006,#9007),.UNSPECIFIED.,.F.,.F.)",
>        true,
>        2,
>        {{-5, -5, 0}, {5, 5, 0}, {35, 5, 0}, {45, -5, 0}},
>        {},
>        {-2, -1, 0, 1, 2, 3, 4},
>        0.0,
>        2.0},
>       {"a curve with knots",
>        "B_SPLINE_CURVE_WITH_KNOTS('',3,({A},#9001,#9002,#9003,#9006,{B}),.UNSPECIFIED.,.F.,.F.,"
>        "(4,1,1,4),(0.,1.,2.5,3.),.UNSPECIFIED.)",
>        true,
>        3,
>        {kA, kP1, kP2, kP3, {35, 5, 0}, kB},
>        {},
>        {0, 0, 0, 0, 1, 2.5, 3, 3, 3, 3},
>        0.0,
>        3.0},
>       {"a rational curve with knots",
>        "(BOUNDED_CURVE()B_SPLINE_CURVE(2,({A},#9001,#9002,#9003,{B}),.UNSPECIFIED.,.F.,.F.)"
>        "B_SPLINE_CURVE_WITH_KNOTS((3,1,1,3),(0.,0.25,0.5,1.),.UNSPECIFIED.)CURVE()"
>        "GEOMETRIC_REPRESENTATION_ITEM()RATIONAL_B_SPLINE_CURVE((1.,0.5,2.,0.75,1.))"
>        "REPRESENTATION_ITEM(''))",
>        true,
>        2,
>        {kA, kP1, kP2, kP3, kB},
>        {1, 0.5, 2, 0.75, 1},
>        {0, 0, 0, 0.25, 0.5, 1, 1, 1},
>        0.0,
>        1.0},
>       {"a rational quasi-uniform curve",
>        "(BOUNDED_CURVE()B_SPLINE_CURVE(2,({A},#9002,{B}),.UNSPECIFIED.,.F.,.F.)CURVE()"
>        "GEOMETRIC_REPRESENTATION_ITEM()QUASI_UNIFORM_CURVE()RATIONAL_B_SPLINE_CURVE((1.,0.5,1.))"
>        "REPRESENTATION_ITEM(''))",
>        true,
>        2,
>        {kA, kP2, kB},
>        {1, 0.5, 1},
>        {0, 0, 0, 1, 1, 1},
>        0.0,
>        1.0},
>       {"a curve that is longer than its edge",
>        "B_SPLINE_CURVE_WITH_KNOTS('',1,(#9008,#9009),.POLYLINE_FORM.,.F.,.F.,(2,2),(0.,6.),"
>        ".UNSPECIFIED.)",
>        true,
>        1,
>        {{-10, 0, 0}, {50, 0, 0}},
>        {},
>        {0, 0, 6, 6},
>        1.0,
>        5.0},
>       {"an edge along a closed curve",
>        kCircleCurve,
>        true,
>        2,
>        ring,
>        {1, w, 1, w, 1, w, 1, w, 1},
>        {0, 0, 0, 0.25, 0.25, 0.5, 0.5, 0.75, 0.75, 1, 1, 1},
>        0.25,
>        0.75},
>       {"an edge against a closed curve, over the place where the curve starts",
>        kCircleCurve,
>        false,
>        2,
>        ring,
>        {1, w, 1, w, 1, w, 1, w, 1},
>        {0, 0, 0, 0.25, 0.25, 0.5, 0.5, 0.75, 0.75, 1, 1, 1},
>        0.25,
>        -0.25},
>   };
>   for (const Form& f : forms) {
>     SCOPED_TRACE(f.name);
>     const fg::io::ImportResult r = import_text(box.with(f.written, kPoints, f.same_sense));
>     const Found got = find_curve(r, box.curve);
>     ASSERT_NE(got.curve, nullptr) << all_diagnostics(r);
>     ASSERT_NE(got.edge, nullptr);
>     // A curve that is read like any other: nothing is said about it, and nothing is wrong.
>     EXPECT_EQ(got.curve->kind, fg::brep::CurveKind::BSpline);
>     EXPECT_EQ(count_at(r, "step.deferred_curve", box.curve), 0u);
>     EXPECT_EQ(count_at(r, "step.unsupported_curve", box.curve), 0u);
>     EXPECT_EQ(r.diagnostics.total(fg::Severity::Error), 0u) << all_diagnostics(r);
>     EXPECT_EQ(r.diagnostics.count("step.edge_direction"), 0u) << all_diagnostics(r);
>     EXPECT_EQ(r.accounting.instances,
>               r.accounting.used + r.accounting.ignored + r.accounting.reported);
>     ASSERT_LT(got.curve->spline, got.model->splines.size());
>     const BSplineCurve& s = got.model->splines[got.curve->spline];
>     EXPECT_EQ(s.degree, f.degree);
>     EXPECT_EQ(s.points, f.points);
>     EXPECT_EQ(s.weights, f.weights);
>     EXPECT_EQ(s.knots, f.knots);
>     const double range = high(s) - low(s);
>     EXPECT_NEAR(got.edge->t0, f.t0, 1e-9 * range);
>     EXPECT_NEAR(got.edge->t1, f.t1, 1e-9 * range);
>     EXPECT_EQ(got.edge->same_sense, f.same_sense);
>     // Drawn, it runs from the edge's first vertex to its second.
>     std::vector<Vec3> line;
>     ASSERT_TRUE(fg::brep::edge_polyline(*got.model, *got.edge, 0.01, line));
>     EXPECT_LE(norm(line.front() - got.model->vertices[got.edge->v0].point), 1e-7);
>     EXPECT_LE(norm(line.back() - got.model->vertices[got.edge->v1].point), 1e-7);
>     EXPECT_EQ(got.model->vertices[got.edge->v0].point, kA);
>     EXPECT_EQ(got.model->vertices[got.edge->v1].point, kB);
>     for (const Vec3& p : line) EXPECT_TRUE(fg::is_finite(p));
>   }
> }
>
> TEST(SplineReader, TheEdgeOverTheStartOfAClosedCurveIsDrawnThroughIt) {
>   const Box box;
>   const fg::io::ImportResult r = import_text(box.with(kCircleCurve, kPoints, false));
>   const Found got = find_curve(r, box.curve);
>   ASSERT_NE(got.edge, nullptr) << all_diagnostics(r);
>   std::vector<Vec3> line;
>   ASSERT_TRUE(fg::brep::edge_polyline(*got.model, *got.edge, 0.001, line));
>   // From (0, 0, 0) over the top of the circle, where the curve starts, to (40, 0, 0).
>   for (const Vec3& p : line) EXPECT_NEAR(norm(p - Vec3{20, 0, 0}), 20.0, 1e-12);
>   EXPECT_LE(distance_to_polyline({20, 20, 0}, line), 0.001);
>   EXPECT_GE(distance_to_polyline({20, -20, 0}, line), 20.0);
>   EXPECT_NEAR(length_of(line), kPi * 20.0, 0.01);
> }
>
> struct Fault {
>   const char* name;
>   const char* written;
>   const char* code;
>   std::uint64_t at;  // the instance that reports it. 0: the curve
> };
>
> TEST(SplineReader, ACurveThatCannotBeReadIsReportedAndItsEdgeIsKept) {
>   const Box box;
>   const Fault faults[] = {
>       {"more knots than the points and the degree allow",
>        "B_SPLINE_CURVE_WITH_KNOTS('',1,({A},{B}),.UNSPECIFIED.,.F.,.F.,(2,3),(0.,1.),.UNSPECIFIED."
>        ")",
>        "step.invalid_geometry", 0},
>       {"knots that decrease",
>        "B_SPLINE_CURVE_WITH_KNOTS('',1,({A},#9001,{B}),.UNSPECIFIED.,.F.,.F.,(2,1,2),(0.,2.,1.),"
>        ".UNSPECIFIED.)",
>        "step.invalid_geometry", 0},
>       {"a knot that is repeated more often than the degree allows",
>        "B_SPLINE_CURVE_WITH_KNOTS('',1,({A},#9001,{B}),.UNSPECIFIED.,.F.,.F.,(2,3),(0.,1.),"
>        ".UNSPECIFIED.)",
>        "step.invalid_geometry", 0},
>       {"no range of parameters",
>        "B_SPLINE_CURVE_WITH_KNOTS('',1,({A},{B}),.UNSPECIFIED.,.F.,.F.,(2,2),(1.,1.),.UNSPECIFIED."
>        ")",
>        "step.invalid_geometry", 0},
>       {"one multiplicity too few",
>        "B_SPLINE_CURVE_WITH_KNOTS('',1,({A},{B}),.UNSPECIFIED.,.F.,.F.,(2,2),(0.,1.,2.),"
>        ".UNSPECIFIED.)",
>        "step.invalid_geometry", 0},
>       {"a multiplicity of zero",
>        "B_SPLINE_CURVE_WITH_KNOTS('',1,({A},{B}),.UNSPECIFIED.,.F.,.F.,(2,0,2),(0.,1.,2.),"
>        ".UNSPECIFIED.)",
>        "step.invalid_geometry", 0},
>       {"degree zero",
>        "B_SPLINE_CURVE_WITH_KNOTS('',0,({A},{B}),.UNSPECIFIED.,.F.,.F.,(1,1,1),(0.,1.,2.),"
>        ".UNSPECIFIED.)",
>        "step.invalid_geometry", 0},
>       {"fewer points than the degree needs",
>        "BEZIER_CURVE('',3,({A},#9001,{B}),.UNSPECIFIED.,.F.,.F.)", "step.invalid_geometry", 0},
>       {"Bezier pieces that do not fit the number of points",
>        "BEZIER_CURVE('',3,({A},#9001,#9002,#9003,{B}),.UNSPECIFIED.,.F.,.F.)",
>        "step.invalid_geometry", 0},
>       {"a weight of zero",
>        "(BOUNDED_CURVE()B_SPLINE_CURVE(2,({A},#9002,{B}),.UNSPECIFIED.,.F.,.F.)CURVE()"
>        "GEOMETRIC_REPRESENTATION_ITEM()QUASI_UNIFORM_CURVE()RATIONAL_B_SPLINE_CURVE((1.,0.,1.))"
>        "REPRESENTATION_ITEM(''))",
>        "step.invalid_geometry", 0},
>       {"one weight too few",
>        "(BOUNDED_CURVE()B_SPLINE_CURVE(2,({A},#9002,{B}),.UNSPECIFIED.,.F.,.F.)CURVE()"
>        "GEOMETRIC_REPRESENTATION_ITEM()QUASI_UNIFORM_CURVE()RATIONAL_B_SPLINE_CURVE((1.,0.5))"
>        "REPRESENTATION_ITEM(''))",
>        "step.invalid_geometry", 0},
>       {"no degree",
>        "B_SPLINE_CURVE_WITH_KNOTS('',$,({A},{B}),.UNSPECIFIED.,.F.,.F.,(2,2),(0.,1.),.UNSPECIFIED."
>        ")",
>        "step.invalid_instance", 0},
>       {"no list of control points",
>        "B_SPLINE_CURVE_WITH_KNOTS('',1,$,.UNSPECIFIED.,.F.,.F.,(2,2),(0.,1.),.UNSPECIFIED.)",
>        "step.invalid_instance", 0},
>       {"a knot that is not a number",
>        "B_SPLINE_CURVE_WITH_KNOTS('',1,({A},{B}),.UNSPECIFIED.,.F.,.F.,(2,2),(0.,'one'),"
>        ".UNSPECIFIED.)",
>        "step.invalid_instance", 0},
>       {"a control point that is not defined",
>        "B_SPLINE_CURVE_WITH_KNOTS('',1,({A},#9999),.UNSPECIFIED.,.F.,.F.,(2,2),(0.,1.),"
>        ".UNSPECIFIED.)",
>        "step.dangling_reference", 0},
>       {"a control point that is a direction",
>        "B_SPLINE_CURVE_WITH_KNOTS('',1,({A},#9020),.UNSPECIFIED.,.F.,.F.,(2,2),(0.,1.),"
>        ".UNSPECIFIED.)",
>        "step.unexpected_type", 9020},
>   };
>   for (const Fault& f : faults) {
>     SCOPED_TRACE(f.name);
>     const fg::io::ImportResult r = import_text(box.with(f.written, kPoints));
>     const Found got = find_curve(r, box.curve);
>     ASSERT_NE(got.curve, nullptr) << all_diagnostics(r);
>     ASSERT_NE(got.edge, nullptr);
>     EXPECT_EQ(got.curve->kind, fg::brep::CurveKind::BSpline);
>     EXPECT_EQ(got.curve->spline, kNoIndex);
>     // The one thing said about the curve is what is wrong with it.
>     EXPECT_EQ(count_at(r, "step.deferred_curve", box.curve), 0u);
>     EXPECT_EQ(count_at(r, f.code, f.at == 0 ? box.curve : f.at), 1u) << all_diagnostics(r);
>     // When the fault lies in another instance, the curve says that it cannot use it.
>     EXPECT_EQ(count_at(r, "step.unusable", box.curve), f.at == 0 ? 0u : 1u) << all_diagnostics(r);
>     EXPECT_EQ(r.diagnostics.total(fg::Severity::Error), f.at == 0 ? 1u : 2u) << all_diagnostics(r);
>     EXPECT_EQ(r.accounting.instances,
>               r.accounting.used + r.accounting.ignored + r.accounting.reported);
>     // The edge stays, at its two vertices, and the shell stays closed. It cannot be drawn.
>     EXPECT_EQ(got.model->edges.size(), 12u);
>     EXPECT_EQ(got.model->vertices[got.edge->v0].point, kA);
>     EXPECT_EQ(got.model->vertices[got.edge->v1].point, kB);
>     ASSERT_EQ(r.parts[0].check.solids.size(), 1u);
>     EXPECT_TRUE(r.parts[0].check.solids[0].shells[0].closed);
>     std::vector<Vec3> line;
>     EXPECT_FALSE(fg::brep::edge_polyline(*got.model, *got.edge, 0.01, line));
>     const fg::brep::Extent box_of = fg::brep::extent_of(*got.model, got.model->solids[0], 0.01);
>     EXPECT_EQ(box_of.edges_not_measured, 1u);
>   }
> }
>
> // A closed edge on a circle of the generated cylinder, with the circle written as a B-spline
> // curve that starts a quarter turn before the edge's vertex.
> struct Ring {
>   std::string text;
>   std::uint64_t curve = 0;
>   fg::brep::Curve was;
>   Vec3 vertex;
>
>   explicit Ring(double gap) {
>     text = read_file("cylinder_seam.stp");
>     const fg::io::ImportResult r = import_text(text);
>     EXPECT_EQ(r.parts.size(), 1u);
>     if (r.parts.size() != 1) return;
>     const fg::brep::Model& m = r.parts[0].model;
>     for (const fg::brep::Edge& e : m.edges) {
>       if (e.v0 != e.v1 || m.curves[e.curve].kind != fg::brep::CurveKind::Circle) continue;
>       was = m.curves[e.curve];
>       curve = was.source.entity_id;
>       vertex = m.vertices[e.v0].point;
>       break;
>     }
>     EXPECT_NE(curve, 0u);
>     // The direction from the centre to the vertex, and the one a quarter turn on.
>     const double r0 = was.params[0];
>     const Vec3 u = (vertex - was.frame.origin) / r0;
>     const Vec3 v = cross(was.frame.z, u);
>     const BSplineCurve c = circle(was.frame.origin, u, v, r0, 3);
>     std::string points;
>     std::string ids;
>     char buffer[200];
>     for (int i = 0; i <= 8; ++i) {
>       Vec3 p = c.points[static_cast<std::size_t>(i)];
>       if (i == 8) p = p + gap * v;  // the curve ends beside its start
>       std::snprintf(buffer, sizeof buffer, "#%d=CARTESIAN_POINT('',(%.16E,%.16E,%.16E));\n",
>                     9100 + i, p.x, p.y, p.z);
>       points += buffer;
>       ids += (i == 0 ? "#" : ",#") + std::to_string(9100 + i);
>     }
>     const std::string written =
>         "(BOUNDED_CURVE()B_SPLINE_CURVE(2,(" + ids +
>         "),.CIRCULAR_ARC.,.T.,.F.)B_SPLINE_CURVE_WITH_KNOTS((3,2,2,2,3),(0.,0.25,0.5,0.75,1.),"
>         ".UNSPECIFIED.)CURVE()GEOMETRIC_REPRESENTATION_ITEM()RATIONAL_B_SPLINE_CURVE((1.,"
>         "0.7071067811865476,1.,0.7071067811865476,1.,0.7071067811865476,1.,0.7071067811865476,"
>         "1.))REPRESENTATION_ITEM(''))";
>     const std::string start = "\n#" + std::to_string(curve) + "=";
>     const std::size_t at = text.find(start);
>     const std::size_t end = text.find(';', at);
>     text.replace(at + start.size(), end - at - start.size(), written);
>     text.insert(text.rfind("ENDSEC;"), points);
>   }
> };
>
> TEST(SplineReader, AClosedEdgeStartsAtItsVertexAndGoesOnceAroundItsCurve) {
>   const Ring ring(0.0);
>   const fg::io::ImportResult r = import_text(ring.text);
>   const Found got = find_curve(r, ring.curve);
>   ASSERT_NE(got.edge, nullptr) << all_diagnostics(r);
>   EXPECT_EQ(r.diagnostics.total(fg::Severity::Error), 0u) << all_diagnostics(r);
>   EXPECT_EQ(r.diagnostics.count("step.edge_curve_not_closed"), 0u);
>   ASSERT_LT(got.curve->spline, got.model->splines.size());
>   // The curve starts a quarter turn before the vertex: a quarter of its range.
>   EXPECT_NEAR(got.edge->t0, 0.25, 1e-9);
>   EXPECT_NEAR(got.edge->t1, got.edge->same_sense ? 1.25 : -0.75, 1e-9);
>   std::vector<Vec3> line;
>   ASSERT_TRUE(fg::brep::edge_polyline(*got.model, *got.edge, 0.001, line));
>   const double radius = ring.was.params[0];
>   EXPECT_LE(norm(line.front() - ring.vertex), 1e-7);
>   EXPECT_LE(norm(line.back() - ring.vertex), 1e-7);
>   for (const Vec3& p : line) EXPECT_NEAR(norm(p - ring.was.frame.origin), radius, 1e-9);
>   EXPECT_LE(length_of(line), 2.0 * kPi * radius);
>   EXPECT_GE(length_of(line), 2.0 * kPi * radius - 0.01);
>   // The solid reaches as far as it did with the circle.
>   const fg::io::ImportResult before = import_text(read_file("cylinder_seam.stp"));
>   const fg::brep::Extent a =
>       fg::brep::extent_of(before.parts[0].model, before.parts[0].model.solids[0], 0.001);
>   const fg::brep::Extent b = fg::brep::extent_of(*got.model, got.model->solids[0], 0.001);
>   EXPECT_LE(norm(a.min - b.min), 0.004);
>   EXPECT_LE(norm(a.max - b.max), 0.004);
> }
>
> TEST(SplineReader, AClosedEdgeOnACurveThatDoesNotCloseIsReportedAndDrawnAlongTheWholeCurve) {
>   const Ring ring(0.5);
>   const fg::io::ImportResult r = import_text(ring.text);
>   const Found got = find_curve(r, ring.curve);
>   ASSERT_NE(got.edge, nullptr) << all_diagnostics(r);
>   EXPECT_EQ(r.diagnostics.count("step.edge_curve_not_closed"), 1u) << all_diagnostics(r);
>   EXPECT_EQ(r.diagnostics.total(fg::Severity::Error), 0u) << all_diagnostics(r);
>   EXPECT_EQ(got.edge->t0, got.edge->same_sense ? 0.0 : 1.0);
>   EXPECT_EQ(got.edge->t1, got.edge->same_sense ? 1.0 : 0.0);
>   std::vector<Vec3> line;
>   ASSERT_TRUE(fg::brep::edge_polyline(*got.model, *got.edge, 0.001, line));
>   EXPECT_GE(length_of(line), 2.0 * kPi * ring.was.params[0] - 0.6);
> }
>
> // --- how far a model reaches ---------------------------------------------------------------------
>
> TEST(Extent, OfASolidWithCircleEdgesIsTheBoxOfItsCircles) {
>   const fg::io::ImportResult r = import_text(read_file("cylinder_seam.stp"));
>   ASSERT_EQ(r.parts.size(), 1u);
>   const fg::brep::Model& m = r.parts[0].model;
>   // The exact box of every circle: its centre, and its radius seen along each coordinate.
>   Vec3 lo{INFINITY, INFINITY, INFINITY};
>   Vec3 hi{-INFINITY, -INFINITY, -INFINITY};
>   int circles = 0;
>   for (const fg::brep::Edge& e : m.edges) {
>     const fg::brep::Curve& c = m.curves[e.curve];
>     if (c.kind != fg::brep::CurveKind::Circle) continue;
>     ++circles;
>     const double rx = c.params[0] * std::hypot(c.frame.x.x, c.frame.y.x);
>     const double ry = c.params[0] * std::hypot(c.frame.x.y, c.frame.y.y);
>     const double rz = c.params[0] * std::hypot(c.frame.x.z, c.frame.y.z);
>     lo = {std::min(lo.x, c.frame.origin.x - rx), std::min(lo.y, c.frame.origin.y - ry),
>           std::min(lo.z, c.frame.origin.z - rz)};
>     hi = {std::max(hi.x, c.frame.origin.x + rx), std::max(hi.y, c.frame.origin.y + ry),
>           std::max(hi.z, c.frame.origin.z + rz)};
>   }
>   ASSERT_EQ(circles, 2);
>   for (const double tolerance : {0.1, 0.001}) {
>     const fg::brep::Extent e = fg::brep::extent_of(m, m.solids[0], tolerance);
>     ASSERT_TRUE(e.valid);
>     EXPECT_EQ(e.faces_beyond_edges, 0u);
>     EXPECT_EQ(e.edges_not_measured, 0u);
>     // A polyline inside a circle: the box can be too small by the tolerance, never too large.
>     const double got_min[3] = {e.min.x, e.min.y, e.min.z};
>     const double got_max[3] = {e.max.x, e.max.y, e.max.z};
>     const double want_min[3] = {lo.x, lo.y, lo.z};
>     const double want_max[3] = {hi.x, hi.y, hi.z};
>     for (int axis = 0; axis < 3; ++axis) {
>       EXPECT_GE(got_min[axis], want_min[axis] - 1e-12) << axis;
>       EXPECT_LE(got_min[axis], want_min[axis] + tolerance) << axis;
>       EXPECT_LE(got_max[axis], want_max[axis] + 1e-12) << axis;
>       EXPECT_GE(got_max[axis], want_max[axis] - tolerance) << axis;
>     }
>   }
> }
>
> TEST(Extent, CountsTheFacesThatCanReachBeyondTheirEdges) {
>   for (const char* name : {"sphere_seam.stp", "sphere_vertex_loop.stp", "torus.stp"}) {
>     const fg::io::ImportResult r = import_text(read_file(name));
>     ASSERT_EQ(r.parts.size(), 1u) << name;
>     const fg::brep::Model& m = r.parts[0].model;
>     const fg::brep::Extent e = fg::brep::extent_of(m, m.solids[0], 0.01);
>     EXPECT_TRUE(e.valid) << name;
>     EXPECT_EQ(e.faces_beyond_edges, m.faces.size()) << name;
>   }
> }
>
> TEST(Extent, IncludesASplineEdgeThatLeavesTheBox) {
>   // The generated box, 40 by 30.5 by 12.7, with one edge written as a quarter circle that bulges
>   // out sideways by 20 (sqrt(2) - 1), and its top written as a B-spline surface.
>   const fg::io::ImportResult r = import_text(read_file("box_bspline.stp"));
>   ASSERT_EQ(r.parts.size(), 1u);
>   const fg::brep::Model& m = r.parts[0].model;
>   ASSERT_EQ(m.splines.size(), 2u);
>   const double tolerance = 0.001;
>   const fg::brep::Extent e = fg::brep::extent_of(m, m.solids[0], tolerance);
>   ASSERT_TRUE(e.valid);
>   EXPECT_LE(norm(e.min), 1e-12);
>   EXPECT_NEAR(e.max.x, 40.0, 1e-12);
>   EXPECT_NEAR(e.max.z, 12.7, 1e-12);
>   const double top = 30.5 + 20.0 * (std::sqrt(2.0) - 1.0);
>   EXPECT_LE(e.max.y, top + 1e-12);
>   EXPECT_GE(e.max.y, top - tolerance);
>   EXPECT_EQ(e.faces_beyond_edges, 1u);
>   EXPECT_EQ(e.edges_not_measured, 0u);
>   // Merging keeps the larger box and adds the counts.
>   fg::brep::Extent sum;
>   fg::brep::merge(sum, e);
>   fg::brep::Extent other;
>   other.valid = true;
>   other.min = {-1, 5, 5};
>   other.max = {2, 6, 50};
>   other.edges_not_measured = 3;
>   fg::brep::merge(sum, other);
>   fg::brep::merge(sum, fg::brep::Extent{});
>   EXPECT_EQ(sum.min, (Vec3{-1.0, e.min.y, e.min.z}));
>   EXPECT_EQ(sum.max, (Vec3{e.max.x, e.max.y, 50.0}));
>   EXPECT_EQ(sum.faces_beyond_edges, 1u);
>   EXPECT_EQ(sum.edges_not_measured, 3u);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Box]] - `contains` [EXTRACTED]
- [[Fault]] - `contains` [EXTRACTED]
- [[Form]] - `contains` [EXTRACTED]
- [[Found_1]] - `contains` [EXTRACTED]
- [[Ring]] - `contains` [EXTRACTED]
- [[TEST()_31]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[all_diagnostics()]] - `contains` [EXTRACTED]
- [[basis()]] - `contains` [EXTRACTED]
- [[brepcheck.h]] - `imports` [EXTRACTED]
- [[brepmodel.h]] - `imports` [EXTRACTED]
- [[by_definition()_1]] - `contains` [EXTRACTED]
- [[circle()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[count_at()]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cubic()]] - `contains` [EXTRACTED]
- [[distance_to_polyline()]] - `contains` [EXTRACTED]
- [[distance_to_segment()]] - `contains` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - `references` [EXTRACTED]
- [[find_curve()]] - `contains` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[high()_1]] - `contains` [EXTRACTED]
- [[import_text()]] - `contains` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[length_of()]] - `contains` [EXTRACTED]
- [[low()_1]] - `contains` [EXTRACTED]
- [[one_edge()]] - `contains` [EXTRACTED]
- [[one_spline_edge()]] - `contains` [EXTRACTED]
- [[quarter()]] - `contains` [EXTRACTED]
- [[read_file()_1]] - `contains` [EXTRACTED]
- [[reader.h]] - `imports` [EXTRACTED]
- [[replace_all()]] - `contains` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[uniform()]] - `contains` [EXTRACTED]
- [[vector_122]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_144