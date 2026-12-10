---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 235"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_235
---

# bezier_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/bezier_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp) · 969 lines

Recent commits:

- 2026-12-07 · `7026b5db9` · bezier: an ellipse as rational pieces, and short arcs with a proven distance from the curve
- 2026-12-06 · `72672e9dc` · brep: curve kernel for B-spline, hyperbola and parabola edges

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The curve kernel for edges that are B-spline curves, hyperbolas or parabolas (P2 criterion 30,
// docs/specs/P2.md, section 12). The references share no code with it: a B-spline by the
// recurrence that defines its basis functions, a hyperbola by the library's cosh and sinh, and
// dense sampling refined by a search.
```

> [!abstract]- Full source (969 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The curve kernel for edges that are B-spline curves, hyperbolas or parabolas (P2 criterion 30,
> // docs/specs/P2.md, section 12). The references share no code with it: a B-spline by the
> // recurrence that defines its basis functions, a hyperbola by the library's cosh and sinh, and
> // dense sampling refined by a search.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <cstdio>
> #include <functional>
> #include <random>
> #include <string>
> #include <utility>
> #include <vector>
>
> #include "brep_support.h"
> #include "fieldgeom/brep/bezier.h"
>
> namespace {
>
> using fg::Box3;
> using fg::Frame3;
> using fg::Interval;
> using fg::IVec3;
> using fg::Vec3;
> using fg::brep::BSplineCurve;
> using fg::brep::Crossing;
> using fg::brep::kEnd;
> using fg::brep::kInside;
> using fg::brep::kStart;
> using fg::brep::Nearest;
> using fg::brep::PieceCurve;
> using fg::brep::PieceTangent;
> using fg::test::between;
> using fg::test::full_tier;
> using fg::test::kPi;
> using fg::test::random_point;
>
> constexpr std::uint64_t kSeed = 0x2d'c0de;
> constexpr int kTopDegree = 11;  // the highest degree met in the sample files
>
> // ------------------------------------------------------------------------- the references
> // A point of a B-spline curve by the recurrence that defines its basis functions.
> Vec3 spline_at(const BSplineCurve& c, double t) {
>   const int p = static_cast<int>(c.degree);
>   const int n = static_cast<int>(c.points.size());
>   const auto knot = [&](int i) { return c.knots[static_cast<std::size_t>(i)]; };
>   // The stretch between two knots that holds t. At the curve's last parameter: the last one.
>   int k = p;
>   for (int i = p; i < n; ++i) {
>     if (knot(i) < knot(i + 1) && knot(i) <= t) {
>       k = i;
>     }
>   }
>   double basis[40] = {};  // basis[j]: the function that starts at knot k - p + j
>   basis[p] = 1.0;
>   for (int d = 1; d <= p; ++d) {
>     for (int j = p - d; j <= p; ++j) {
>       const int i = k - p + j;
>       double v = 0.0;
>       if (const double left = knot(i + d) - knot(i); left > 0.0) {
>         v += (t - knot(i)) / left * basis[j];
>       }
>       if (j < p) {
>         if (const double right = knot(i + d + 1) - knot(i + 1); right > 0.0) {
>           v += (knot(i + d + 1) - t) / right * basis[j + 1];
>         }
>       }
>       basis[j] = v;
>     }
>   }
>   Vec3 sum{};
>   double weight = 0.0;
>   for (int j = 0; j <= p; ++j) {
>     const auto i = static_cast<std::size_t>(k - p + j);
>     const double w = basis[j] * (c.weights.empty() ? 1.0 : c.weights[i]);
>     sum = sum + w * c.points[i];
>     weight += w;
>   }
>   return sum / weight;
> }
>
> Vec3 random_direction(std::mt19937_64& rng) {
>   for (;;) {
>     const Vec3 v = random_point(rng, 1.0);
>     const double len = norm(v);
>     if (len > 0.1 && len <= 1.0) {
>       return v / len;
>     }
>   }
> }
>
> Frame3 random_frame(std::mt19937_64& rng, double reach) {
>   const Vec3 z = random_direction(rng);
>   const Vec3 x = fg::any_perpendicular(z);
>   return {random_point(rng, reach), x, cross(z, x), z};
> }
>
> // One stretch of a curve: by its definition, and as the kernel's pieces.
> struct Ref {
>   std::string what;
>   std::function<Vec3(double)> at;                // the curve by its definition
>   std::vector<std::pair<double, double>> spans;  // its smooth parts, in the definition's parameter
>   // Where the kernel's piece i, at its own parameter 0 to 1, is in the definition's parameter.
>   std::function<double(std::size_t, double)> to_ref;
>   PieceCurve pieces;
>   // Dense samples, in order. Every smooth part has its own, from its start to its end, so the
>   // place where two parts meet is there twice.
>   std::vector<double> ts;
>   std::vector<Vec3> pts;
>   std::vector<std::size_t> first;  // where the samples of each smooth part start, and the end
>   double size = 1.0;               // roughly how far the stretch reaches
> };
>
> void sample(Ref& r, int per_span) {
>   for (const auto& span : r.spans) {
>     r.first.push_back(r.ts.size());
>     for (int i = 0; i <= per_span; ++i) {
>       const double t = span.first + (span.second - span.first) * i / per_span;
>       r.ts.push_back(t);
>       r.pts.push_back(r.at(t));
>     }
>   }
>   r.first.push_back(r.ts.size());
>   Box3 box{r.pts[0], r.pts[0]};
>   for (const Vec3& p : r.pts) {
>     box = hull(box, Box3{p, p});
>   }
>   r.size = std::max(1.0, norm(box.hi - box.lo));
> }
>
> BSplineCurve random_spline(std::mt19937_64& rng, int degree, bool rational) {
>   BSplineCurve c;
>   c.degree = static_cast<std::uint32_t>(degree);
>   const int n = degree + 1 + static_cast<int>(rng() % 6);
>   // The control points are a walk, so that the curve looks like an edge and not like a tangle.
>   Vec3 at = random_point(rng, 20.0);
>   const double step = between(rng, 1.0, 9.0);
>   for (int i = 0; i < n; ++i) {
>     c.points.push_back(at);
>     at = at + random_point(rng, step);
>     if (rational) {
>       c.weights.push_back(between(rng, 0.3, 3.0));
>     }
>   }
>   // Knots that never decrease. Most curves reach their end points (their first and last knots
>   // count degree + 1 times). Inside, a knot counts at most `degree` times: the curve stays in
>   // one piece.
>   const bool clamped = rng() % 4 != 0;
>   const int count = n + degree + 1;
>   double t = between(rng, -3.0, 3.0);
>   int run = 1;
>   for (int i = 0; i < count; ++i) {
>     bool repeat = false;
>     if (i > 0) {
>       const bool at_end = i <= degree || i >= n + 1;
>       repeat = at_end ? clamped : (run < degree && rng() % 4 == 0);
>       if (i == degree + 1 || i == n) {
>         repeat = repeat && i != degree + 1;  // the range of parameters is never empty
>       }
>       if (run >= degree + 1) {
>         repeat = false;
>       }
>     }
>     if (i == n && clamped) {
>       repeat = false;  // the last knot is a new one, counted degree + 1 times
>     }
>     if (repeat) {
>       ++run;
>     } else {
>       if (i > 0) {
>         t += between(rng, 0.2, 2.0);
>       }
>       run = 1;
>     }
>     c.knots.push_back(t);
>   }
>   return c;
> }
>
> Ref spline_ref(std::mt19937_64& rng, int degree, bool rational) {
>   Ref r;
>   const auto c = std::make_shared<BSplineCurve>(random_spline(rng, degree, rational));
>   const std::size_t n = c->points.size();
>   const double lo = c->knots[c->degree];
>   const double hi = c->knots[n];
>   double t0 = lo;
>   double t1 = hi;
>   if (rng() % 2 == 0) {
>     t0 = lo + (hi - lo) * between(rng, 0.0, 0.45);
>     t1 = hi - (hi - lo) * between(rng, 0.0, 0.45);
>   }
>   r.what = std::string(rational ? "rational" : "polynomial") + " B-spline of degree " +
>            std::to_string(degree) + " with " + std::to_string(n) + " points";
>   r.at = [c](double t) { return spline_at(*c, t); };
>   for (std::size_t k = c->degree; k < n; ++k) {
>     const double a = std::max(c->knots[k], t0);
>     const double b = std::min(c->knots[k + 1], t1);
>     if (a < b) {
>       r.spans.emplace_back(a, b);
>     }
>   }
>   const auto spans = r.spans;
>   r.to_ref = [spans](std::size_t i, double t) {
>     return spans[i].first + (spans[i].second - spans[i].first) * t;
>   };
>   const char* why = fg::brep::add_spline(*c, t0, t1, r.pieces);
>   EXPECT_EQ(why, nullptr) << r.what << ": " << (why != nullptr ? why : "");
>   sample(r, std::max(96, 24 * (degree + 1)));
>   return r;
> }
>
> Ref hyperbola_ref(std::mt19937_64& rng) {
>   Ref r;
>   const Frame3 f = random_frame(rng, 20.0);
>   const double a = between(rng, 0.5, 15.0);
>   const double b = between(rng, 0.5, 15.0);
>   const double u0 = between(rng, -2.0, 1.5);
>   const double u1 = u0 + between(rng, 0.05, 2.5);
>   r.what = "hyperbola";
>   r.at = [=](double u) { return f.origin + (a * std::cosh(u)) * f.x + (b * std::sinh(u)) * f.y; };
>   r.spans.emplace_back(u0, u1);
>   const double s0 = std::tanh(0.5 * u0);
>   const double s1 = std::tanh(0.5 * u1);
>   r.to_ref = [=](std::size_t, double t) { return 2.0 * std::atanh(s0 + (s1 - s0) * t); };
>   const char* why = fg::brep::add_hyperbola(f, a, b, s0, s1, r.pieces);
>   EXPECT_EQ(why, nullptr) << (why != nullptr ? why : "");
>   sample(r, 600);
>   return r;
> }
>
> Ref parabola_ref(std::mt19937_64& rng) {
>   Ref r;
>   const Frame3 f = random_frame(rng, 20.0);
>   const double focal = between(rng, 0.2, 10.0);
>   const double u0 = between(rng, -3.0, 2.5);
>   const double u1 = u0 + between(rng, 0.05, 3.5);
>   r.what = "parabola";
>   r.at = [=](double u) { return f.origin + (focal * u * u) * f.x + (2.0 * focal * u) * f.y; };
>   r.spans.emplace_back(u0, u1);
>   r.to_ref = [=](std::size_t, double t) { return u0 + (u1 - u0) * t; };
>   const char* why = fg::brep::add_parabola(f, focal, u0, u1, r.pieces);
>   EXPECT_EQ(why, nullptr) << (why != nullptr ? why : "");
>   sample(r, 600);
>   return r;
> }
>
> // Curve number i of the test set: B-splines of every degree from 1 to 11, with weights and
> // without, and one hyperbola and one parabola in every twelve.
> Ref curve(std::mt19937_64& rng, int i) {
>   switch (i % 12) {
>     case 10:
>       return hyperbola_ref(rng);
>     case 11:
>       return parabola_ref(rng);
>     default:
>       return spline_ref(rng, 1 + (i / 12 * 10 + i % 12) % kTopDegree, (i / 12 + i % 12) % 2 == 1);
>   }
> }
>
> struct Brute {
>   double distance = 0.0;
>   double t = 0.0;
> };
>
> // The nearest point of the stretch: every dense sample that is lower than its neighbours is
> // followed to the floor of its valley. Each smooth part is searched on its own: at a corner
> // between two parts the distance can have a valley on either side, and a search across the
> // corner would settle in one of them and miss the other.
> Brute brute_nearest(const Ref& r, const Vec3& p) {
>   std::vector<double> d(r.pts.size());
>   for (std::size_t i = 0; i < d.size(); ++i) {
>     d[i] = norm(r.pts[i] - p);
>   }
>   const auto f = [&](double t) { return norm(r.at(t) - p); };
>   Brute best{d[0], r.ts[0]};
>   for (std::size_t part = 0; part + 1 < r.first.size(); ++part) {
>     const std::size_t from = r.first[part];
>     const std::size_t to = r.first[part + 1] - 1;
>     for (std::size_t i = from; i <= to; ++i) {
>       if ((i > from && d[i - 1] < d[i]) || (i < to && d[i + 1] < d[i])) {
>         continue;
>       }
>       double lo = r.ts[i > from ? i - 1 : from];
>       double hi = r.ts[i < to ? i + 1 : to];
>       for (int k = 0; k < 70; ++k) {
>         const double m1 = lo + (hi - lo) / 3;
>         const double m2 = hi - (hi - lo) / 3;
>         if (f(m1) <= f(m2)) {
>           hi = m2;
>         } else {
>           lo = m1;
>         }
>       }
>       Brute local{f(0.5 * (lo + hi)), 0.5 * (lo + hi)};
>       if (d[i] < local.distance) {
>         local = {d[i], r.ts[i]};
>       }
>       if (local.distance < best.distance) {
>         best = local;
>       }
>     }
>   }
>   return best;
> }
>
> // Query points all around the stretch, and others a hair's breadth from it.
> Vec3 query_point(const Ref& r, std::mt19937_64& rng, int j) {
>   const Vec3 on = r.pts[rng() % r.pts.size()];
>   switch (j % 4) {
>     case 0:
>       return on + random_point(rng, r.size);
>     case 1:
>       return on + random_point(rng, 0.05 * r.size);
>     case 2:
>       return on + std::pow(10.0, between(rng, -7.0, -1.0)) * random_direction(rng);
>     default:
>       return r.pts[0] + (r.pts.back() - r.pts[0]) * between(rng, -0.5, 1.5) +
>              random_point(rng, 0.3 * r.size);
>   }
> }
>
> // --------------------------------------------------------------------------------- the pieces
> TEST(Bezier, ThePiecesAreTheCurve) {
>   std::mt19937_64 rng(kSeed);
>   const int curves = full_tier() ? 1200 : 240;
>   double widest = 0.0;
>   for (int i = 0; i < curves; ++i) {
>     const Ref r = curve(rng, i);
>     ASSERT_EQ(r.pieces.pieces.size(), r.spans.size()) << r.what << ", curve " << i;
>     const double near = 1e-10 * r.size;
>     for (std::size_t k = 0; k < r.spans.size(); ++k) {
>       const fg::brep::Piece& piece = r.pieces.pieces[k];
>       for (int j = 0; j <= 8; ++j) {
>         const double t = j / 8.0;
>         const IVec3 got = point_at(r.pieces, static_cast<std::uint32_t>(k), Interval(t));
>         const Vec3 want = r.at(r.to_ref(k, t));
>         ASSERT_TRUE(got.is_valid()) << r.what;
>         EXPECT_TRUE(inflate(got, near).contains(want))
>             << r.what << ", curve " << i << ", piece " << k << " at " << t << ": off by "
>             << norm(got.mid() - want);
>         EXPECT_TRUE(inflate(IVec3(piece.box), near).contains(want)) << r.what << ": the box";
>         EXPECT_TRUE(inflate(IVec3(r.pieces.box), near).contains(want)) << r.what;
>         widest = std::max(widest, rad(got) / r.size);
>       }
>       // A parameter that is an interval gives a box around that part of the piece.
>       const IVec3 part = point_at(r.pieces, static_cast<std::uint32_t>(k), Interval(0.25, 0.5));
>       for (const double t : {0.25, 0.3, 0.41, 0.5}) {
>         EXPECT_TRUE(inflate(part, near).contains(r.at(r.to_ref(k, t)))) << r.what;
>       }
>       if (k > 0) {
>         // The pieces join end to end.
>         const IVec3 before = point_at(r.pieces, static_cast<std::uint32_t>(k - 1), Interval(1.0));
>         const IVec3 here = point_at(r.pieces, static_cast<std::uint32_t>(k), Interval(0.0));
>         EXPECT_LE(norm(before.mid() - here.mid()), near) << r.what;
>       }
>     }
>     EXPECT_LE(norm(start_of(r.pieces).mid() - r.pts.front()), near) << r.what;
>     EXPECT_LE(norm(end_of(r.pieces).mid() - r.pts.back()), near) << r.what;
>     // The way the curve runs at its two ends.
>     const double h = 1e-6;
>     const double first = r.spans.front().first;
>     const double last = r.spans.back().second;
>     const Vec3 leave = r.at(first + h * (r.spans.front().second - first)) - r.at(first);
>     const Vec3 arrive = r.at(last) - r.at(last - h * (last - r.spans.back().first));
>     if (norm(leave) > 1e-9 * r.size && norm(arrive) > 1e-9 * r.size) {
>       EXPECT_GT(dot(travel_at(r.pieces, false), leave / norm(leave)), 1.0 - 1e-4) << r.what;
>       EXPECT_GT(dot(travel_at(r.pieces, true), arrive / norm(arrive)), 1.0 - 1e-4) << r.what;
>     }
>     if (::testing::Test::HasFailure()) {
>       FAIL() << "curve " << i;
>     }
>   }
>   std::printf(
>       "[ measured ] %d curves: the widest box of a control-point evaluation is %.3g of "
>       "the curve's size\n",
>       curves, widest);
>   EXPECT_LE(widest, 1e-11);
> }
>
> // --------------------------------------------------------------- criterion 30, nearest point
> TEST(Bezier, TheDistanceIntervalContainsTheSlowSearch) {
>   std::mt19937_64 rng(kSeed + 1);
>   const int curves = full_tier() ? 1000 : 120;
>   const int per_curve = full_tier() ? 100 : 25;
>   double widest = 0.0;
>   std::string widest_at;
>   long long points = 0;
>   long long inside = 0;
>   long long at_end = 0;
>   for (int i = 0; i < curves; ++i) {
>     const Ref r = curve(rng, i);
>     for (int j = 0; j < per_curve; ++j) {
>       const Vec3 p = query_point(r, rng, j);
>       const Nearest got = nearest_on(r.pieces, p);
>       const Brute want = brute_nearest(r, p);
>       const double slack = 1e-9 * (r.size + want.distance);
>       char where[200];
>       std::snprintf(where, sizeof where, " %s, curve %d, point %d (%.17g, %.17g, %.17g)",
>                     r.what.c_str(), i, j, p.x, p.y, p.z);
>       ASSERT_TRUE(got.distance.is_valid()) << where;
>       EXPECT_LE(got.distance.lo(), want.distance + slack) << where;
>       EXPECT_GE(got.distance.hi(), want.distance - slack) << where;
>       // The point is on the stretch, and no farther away than the upper end says.
>       const Vec3 q = got.point.mid();
>       EXPECT_LE(norm(q - p), got.distance.hi() + rad(got.point) + 1e-12) << where;
>       EXPECT_LE(brute_nearest(r, q).distance, 1e-8 * r.size) << where;
>       // Where it lies.
>       ASSERT_NE(got.where, 0) << where;
>       const double first = r.ts.front();
>       const double last = r.ts.back();
>       const double edge = 1e-6 * (last - first);
>       if (want.t - first < edge) {
>         EXPECT_TRUE(got.where & (kStart | kInside)) << where;
>       } else if (last - want.t < edge) {
>         EXPECT_TRUE(got.where & (kEnd | kInside)) << where;
>       } else {
>         EXPECT_TRUE(got.where & kInside) << where;
>         ++inside;
>       }
>       at_end += (got.where & kInside) == 0 ? 1 : 0;
>       const double width = got.distance.hi() - got.distance.lo();
>       if (width > widest) {
>         widest = width;
>         widest_at = where;
>       }
>       ++points;
>       if (::testing::Test::HasFailure()) {
>         FAIL() << "stopped at the first curve that fails";
>       }
>     }
>   }
>   std::printf(
>       "[ measured ] %lld points on %d curves: nearest strictly inside %lld, certainly at "
>       "an end %lld; the widest distance interval is %.3g mm,%s\n",
>       points, curves, inside, at_end, widest, widest_at.c_str());
>   EXPECT_LE(widest, 1e-6);
> }
>
> // ------------------------------------------------------------ criterion 30, crossing a plane
> TEST(Bezier, CrossingsOfAPlaneAreTheSignChanges) {
>   std::mt19937_64 rng(kSeed + 2);
>   const int curves = full_tier() ? 1000 : 120;
>   const int per_curve = full_tier() ? 100 : 25;
>   long long planes = 0;
>   long long certain_total = 0;
>   long long unsure_total = 0;
>   long long with_unsure = 0;
>   double widest = 0.0;
>   std::vector<Crossing> found;
>   for (int i = 0; i < curves; ++i) {
>     const Ref r = curve(rng, i);
>     const std::size_t n = r.pts.size();
>     for (int j = 0; j < per_curve; ++j) {
>       // A plane through a point of the stretch, or close to one, or through an end.
>       Vec3 a = r.pts[rng() % n];
>       if (j % 5 == 1) {
>         a = a + random_point(rng, 0.05 * r.size);
>       } else if (j % 5 == 2) {
>         a = j % 2 == 0 ? r.pts.front() : r.pts.back();
>       } else if (j % 5 == 3) {
>         a = a + random_point(rng, r.size);
>       }
>       const Vec3 m = random_direction(rng);
>       crossings(r.pieces, IVec3(a), IVec3(m), found);
>       char where[240];
>       std::snprintf(where, sizeof where,
>                     " %s, curve %d, plane %d through (%.17g, %.17g, %.17g), normal (%.17g, "
>                     "%.17g, %.17g)",
>                     r.what.c_str(), i, j, a.x, a.y, a.z, m.x, m.y, m.z);
>       const auto g = [&](double t) { return dot(r.at(t) - a, m); };
>       // The sign changes of a dense sampling, each narrowed down to a point.
>       const double tiny = 1e-9 * r.size;
>       std::vector<Vec3> changes;
>       double before = dot(r.pts[0] - a, m);
>       for (std::size_t k = 1; k < n; ++k) {
>         const double here = dot(r.pts[k] - a, m);
>         // An end of the stretch that lies in the plane is on neither side: the sign of the
>         // rounding error there is no sign change.
>         const bool at_an_end =
>             (k == 1 && std::fabs(before) <= tiny) || (k + 1 == n && std::fabs(here) <= tiny);
>         if ((before < 0.0) != (here < 0.0) && !at_an_end) {
>           double lo = r.ts[k - 1];
>           double hi = r.ts[k];
>           const bool rising = before < 0.0;
>           for (int step = 0; step < 60; ++step) {
>             const double mid = 0.5 * (lo + hi);
>             ((g(mid) < 0.0) == rising ? lo : hi) = mid;
>           }
>           changes.push_back(r.at(0.5 * (lo + hi)));
>         }
>         before = here;
>       }
>       // Every sign change lies in a place the kernel reports.
>       for (const Vec3& x : changes) {
>         const bool held = std::any_of(found.begin(), found.end(), [&](const Crossing& c) {
>           return inflate(c.at, 1e-7 * r.size).contains(x);
>         });
>         if (held) continue;
>         std::string reported;
>         for (const Crossing& c : found) {
>           char one[200];
>           const Vec3 mid = c.at.mid();
>           std::snprintf(one, sizeof one, "\n  %s at (%.17g, %.17g, %.17g) within %.3g",
>                         c.certain ? "certain" : "unsure", mid.x, mid.y, mid.z, rad(c.at));
>           reported += one;
>         }
>         ADD_FAILURE() << "a sign change at (" << x.x << ", " << x.y << ", " << x.z
>                       << ") is not reported:" << where << "\nreported:" << reported;
>       }
>       // Every certain crossing is a sign change: next to it the curve is on both sides.
>       int certain = 0;
>       int unsure = 0;
>       for (const Crossing& c : found) {
>         ASSERT_TRUE(c.at.is_valid()) << where;
>         if (!c.certain) {
>           ++unsure;
>           continue;
>         }
>         ++certain;
>         widest = std::max(widest, rad(c.at));
>         EXPECT_LE(rad(c.at), 1e-7 * r.size) << where;
>         const Brute on = brute_nearest(r, c.at.mid());
>         EXPECT_LE(on.distance, 1e-8 * r.size) << "a crossing off the curve:" << where;
>         EXPECT_LE(std::fabs(dot(c.at.mid() - a, m)), 1e-8 * r.size) << where;
>         const double h = 1e-5 * (r.ts.back() - r.ts.front());
>         const double below = g(std::max(r.ts.front(), on.t - h));
>         const double above = g(std::min(r.ts.back(), on.t + h));
>         if (std::fabs(below) > tiny && std::fabs(above) > tiny) {
>           EXPECT_NE(below < 0.0, above < 0.0)
>               << "a certain crossing without a sign change:" << where;
>         }
>       }
>       // No sign change is counted twice.
>       for (std::size_t x = 0; x < found.size(); ++x) {
>         for (std::size_t y = x + 1; y < found.size(); ++y) {
>           if (found[x].certain && found[y].certain) {
>             EXPECT_GT(norm(found[x].at.mid() - found[y].at.mid()), 0.0)
>                 << "one crossing reported twice:" << where;
>           }
>         }
>       }
>       // Where nothing is left unsure, the count is odd exactly when the two ends of the
>       // stretch lie on different sides of the plane.
>       const double g0 = g(r.ts.front());
>       const double g1 = g(r.ts.back());
>       if (unsure == 0 && std::fabs(g0) > tiny && std::fabs(g1) > tiny) {
>         EXPECT_EQ(certain % 2 != 0, (g0 < 0.0) != (g1 < 0.0)) << "the parity is wrong:" << where;
>         EXPECT_GE(certain, static_cast<int>(changes.size())) << where;
>       }
>       ++planes;
>       certain_total += certain;
>       unsure_total += unsure;
>       with_unsure += unsure != 0 ? 1 : 0;
>       if (::testing::Test::HasFailure()) {
>         FAIL() << "stopped at the first plane that fails";
>       }
>     }
>   }
>   std::printf(
>       "[ measured ] %lld planes on %d curves: %lld certain crossings, the widest placed "
>       "within %.3g mm; %lld places left unsure on %lld planes (%.2f%%)\n",
>       planes, curves, certain_total, widest, unsure_total, with_unsure,
>       100.0 * static_cast<double>(with_unsure) / static_cast<double>(planes));
> }
>
> // --------------------------------------------------------------------- special positions
> // A circle as a rational B-spline of degree 2, the way CAD systems write it: nine points, the
> // corner ones with weight 1 / sqrt(2).
> BSplineCurve circle_spline(double radius) {
>   BSplineCurve c;
>   c.degree = 2;
>   const double h = std::sqrt(0.5);
>   const double x[9] = {1, 1, 0, -1, -1, -1, 0, 1, 1};
>   const double y[9] = {0, 1, 1, 1, 0, -1, -1, -1, 0};
>   for (int i = 0; i < 9; ++i) {
>     c.points.push_back({radius * x[i], radius * y[i], 0.0});
>     c.weights.push_back(i % 2 == 0 ? 1.0 : h);
>   }
>   c.knots = {0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 4};
>   return c;
> }
>
> TEST(Bezier, PointsWhereEveryPlaceIsAsNear) {
>   const double radius = 12.5;
>   const BSplineCurve c = circle_spline(radius);
>   PieceCurve whole;
>   ASSERT_EQ(fg::brep::add_spline(c, 0.0, 4.0, whole), nullptr);
>   ASSERT_EQ(whole.pieces.size(), 4U);
>   // The centre, and points of the axis: every point of the circle is as near.
>   for (const double z : {0.0, 1e-9, 0.3, -7.0, 40.0}) {
>     const Nearest got = nearest_on(whole, Vec3{0.0, 0.0, z});
>     const double want = std::sqrt(radius * radius + z * z);
>     EXPECT_LE(got.distance.lo(), want) << z;
>     EXPECT_GE(got.distance.hi(), want) << z;
>     EXPECT_LE(got.distance.hi() - got.distance.lo(), 1e-9) << z;
>     EXPECT_TRUE(got.where & kInside) << z;
>   }
>   // Beside the axis the nearest point is one place again.
>   std::mt19937_64 rng(kSeed + 3);
>   for (int i = 0; i < 400; ++i) {
>     const Vec3 p = random_point(rng, 30.0);
>     const double rho = std::hypot(p.x, p.y);
>     const double want = std::hypot(rho - radius, p.z);
>     const Nearest got = nearest_on(whole, p);
>     EXPECT_LE(got.distance.lo(), want + 1e-12) << i;
>     EXPECT_GE(got.distance.hi(), want - 1e-12) << i;
>     EXPECT_LE(got.distance.hi() - got.distance.lo(), 1e-9) << i;
>   }
>   // A quarter of it: beyond its ends the nearer end is the nearest point.
>   PieceCurve quarter;
>   ASSERT_EQ(fg::brep::add_spline(c, 0.0, 1.0, quarter), nullptr);
>   const Nearest behind = nearest_on(quarter, Vec3{-3.0, -4.0, 1.0});
>   EXPECT_TRUE(behind.where & (kStart | kEnd));
>   EXPECT_FALSE(behind.where & kInside);
> }
>
> TEST(Bezier, PointsOnTheCurveAtItsEndsAndAtACorner) {
>   std::mt19937_64 rng(kSeed + 4);
>   for (int i = 0; i < 60; ++i) {
>     const Ref r = curve(rng, i);
>     // Points of the curve itself: the distance interval starts at zero or next to it.
>     for (std::size_t k = 0; k < r.pts.size(); k += 37) {
>       const Nearest got = nearest_on(r.pieces, r.pts[k]);
>       EXPECT_LE(got.distance.lo(), 1e-9 * r.size) << r.what;
>       EXPECT_LE(got.distance.hi(), 1e-9 * r.size) << r.what;
>     }
>     // Its two ends, and points beyond them along the way the curve runs there.
>     const Vec3 start = start_of(r.pieces).mid();
>     const Vec3 end = end_of(r.pieces).mid();
>     EXPECT_TRUE(nearest_on(r.pieces, start).where & kStart) << r.what;
>     EXPECT_TRUE(nearest_on(r.pieces, end).where & kEnd) << r.what;
>   }
>   // A curve of degree 1 is a chain of straight pieces with corners. Outside a corner the corner
>   // itself is the nearest point, and it counts as inside the stretch.
>   BSplineCurve chain;
>   chain.degree = 1;
>   chain.points = {{0, 0, 0}, {10, 0, 0}, {10, 10, 0}, {0, 10, 5}};
>   chain.knots = {0, 0, 1, 2, 3, 3};
>   PieceCurve pieces;
>   ASSERT_EQ(fg::brep::add_spline(chain, 0.0, 3.0, pieces), nullptr);
>   ASSERT_EQ(pieces.pieces.size(), 3U);
>   const Nearest corner = nearest_on(pieces, Vec3{13.0, -4.0, 0.0});
>   EXPECT_EQ(corner.where, kInside);
>   EXPECT_LE(corner.distance.lo(), 5.0);
>   EXPECT_GE(corner.distance.hi(), 5.0);
>   EXPECT_LE(corner.distance.hi() - corner.distance.lo(), 1e-12);
>   EXPECT_LE(norm(corner.point.mid() - Vec3{10.0, 0.0, 0.0}), 1e-12);
>   PieceTangent tangent;
>   nearest_on(pieces, Vec3{13.0, -4.0, 0.0}, &tangent);
>   EXPECT_FALSE(tangent.only);  // a corner has no one direction
>   // Beside the middle of a straight piece the curve has one direction.
>   const Nearest beside = nearest_on(pieces, Vec3{4.0, -2.0, 1.0}, &tangent);
>   EXPECT_EQ(beside.where, kInside);
>   ASSERT_TRUE(tangent.only);
>   EXPECT_GT(tangent.way.x.lo(), 0.0);
>   EXPECT_LE(std::fabs(tangent.way.y.mid()), 1e-12);
>   // A plane through a corner: the place is reported, and it is not called certain.
>   std::vector<Crossing> found;
>   crossings(pieces, IVec3(Vec3{10.0, 0.0, 0.0}), IVec3(Vec3{1.0, 1.0, 1.0} / std::sqrt(3.0)),
>             found);
>   ASSERT_FALSE(found.empty());
>   for (const Crossing& c : found) {
>     EXPECT_FALSE(c.certain);
>     EXPECT_LE(norm(c.at.mid() - Vec3{10.0, 0.0, 0.0}), 1e-9);
>   }
>   // A plane that a piece lies in: reported, never certain.
>   crossings(pieces, IVec3(Vec3{0.0, 0.0, 0.0}), IVec3(Vec3{0.0, 0.0, 1.0}), found);
>   ASSERT_FALSE(found.empty());
>   for (const Crossing& c : found) {
>     EXPECT_FALSE(c.certain);
>   }
>   // A plane well away from the stretch: nothing.
>   crossings(pieces, IVec3(Vec3{0.0, 0.0, -3.0}), IVec3(Vec3{0.0, 0.0, 1.0}), found);
>   EXPECT_TRUE(found.empty());
> }
>
> // --------------------------------------------------------------------------- what is refused
> TEST(Bezier, CurvesThatCannotBeReadAreRefusedWithAReason) {
>   std::mt19937_64 rng(kSeed + 5);
>   PieceCurve out;
>   const auto refused = [&](const BSplineCurve& c, double t0, double t1, const char* word) {
>     const char* why = fg::brep::add_spline(c, t0, t1, out);
>     ASSERT_NE(why, nullptr) << word;
>     EXPECT_NE(std::string(why).find(word), std::string::npos) << why;
>     EXPECT_TRUE(out.pieces.empty());
>     EXPECT_TRUE(out.xyz.empty());
>     EXPECT_TRUE(out.w.empty());
>   };
>   BSplineCurve good = random_spline(rng, 3, true);
>   const double lo = good.knots[3];
>   const double hi = good.knots[good.points.size()];
>   ASSERT_EQ(fg::brep::add_spline(good, lo, hi, out), nullptr);
>   out = PieceCurve{};
>
>   BSplineCurve c = good;
>   c.weights[1] = -0.5;
>   refused(c, lo, hi, "weight");
>   c = good;
>   c.weights[2] = 0.0;
>   refused(c, lo, hi, "weight");
>   c = good;
>   std::swap(c.knots[3], c.knots[4]);
>   c.knots[4] = c.knots[3] - 1.0;
>   refused(c, lo, hi, "knots");
>   c = good;
>   c.knots.pop_back();
>   refused(c, lo, hi, "knots");
>   c = good;
>   c.points[0].y = std::numeric_limits<double>::quiet_NaN();
>   refused(c, lo, hi, "number");
>   c = good;
>   c.weights.pop_back();
>   refused(c, lo, hi, "weight");
>   refused(good, hi, lo, "length");
>   refused(good, lo, lo, "length");
>   refused(random_spline(rng, 17, false), 0.0, 1.0, "degree");
>   // A knot inside the range that counts degree + 1 times: the curve is in two pieces there.
>   c = BSplineCurve{};
>   c.degree = 2;
>   c.points = {{0, 0, 0}, {1, 1, 0}, {2, 0, 0}, {5, 0, 0}, {6, 1, 0}, {7, 0, 0}};
>   c.knots = {0, 0, 0, 1, 1, 1, 2, 2, 2};
>   refused(c, 0.0, 2.0, "one piece");
>   // One side of that knot alone is a curve like any other.
>   EXPECT_EQ(fg::brep::add_spline(c, 0.0, 1.0, out), nullptr);
>   out = PieceCurve{};
>
>   const Frame3 f = random_frame(rng, 5.0);
>   const auto conic = [&](const char* why, const char* word) {
>     ASSERT_NE(why, nullptr) << word;
>     EXPECT_NE(std::string(why).find(word), std::string::npos) << why;
>     EXPECT_TRUE(out.pieces.empty());
>   };
>   conic(fg::brep::add_hyperbola(f, 0.0, 2.0, -0.5, 0.5, out), "axis");
>   conic(fg::brep::add_hyperbola(f, 3.0, -2.0, -0.5, 0.5, out), "axis");
>   conic(fg::brep::add_hyperbola(f, 3.0, 2.0, 0.5, 0.5, out), "length");
>   conic(fg::brep::add_hyperbola(f, 3.0, 2.0, -0.5, 1.0, out), "far");
>   conic(fg::brep::add_parabola(f, 0.0, -1.0, 1.0, out), "focal");
>   conic(fg::brep::add_parabola(f, 2.0, 1.0, -1.0, out), "length");
>   EXPECT_EQ(fg::brep::add_hyperbola(f, 3.0, 2.0, -0.5, 0.5, out), nullptr);
>   EXPECT_EQ(fg::brep::add_parabola(f, 2.0, -1.0, 1.0, out), nullptr);
>   EXPECT_EQ(out.pieces.size(), 2U);
> }
>
> // ---------------------------------------------------------------------------------- ellipses
> // A stretch of an ellipse from the angle u0 on, of each of the four kinds.
> struct Turn {
>   fg::brep::Stretch st;
>   double u0 = 0.0;
>   double angle = 0.0;
> };
> Turn random_turn(std::mt19937_64& rng, int kind) {
>   Turn t;
>   t.st.kind = fg::brep::CurveKind::Ellipse;
>   t.st.frame = random_frame(rng, 20.0);
>   t.st.a = between(rng, 0.5, 15.0);
>   t.st.b = between(rng, 0.5, 15.0);
>   t.u0 = between(rng, -kPi, kPi);
>   t.st.d0 = {std::cos(t.u0), std::sin(t.u0)};
>   switch (kind % 4) {
>     case 0:
>       t.st.sweep = fg::brep::Sweep::Minor;
>       t.angle = kind % 8 == 0 ? between(rng, 1e-3, 0.1) : between(rng, 0.1, kPi - 1e-3);
>       break;
>     case 1:
>       t.st.sweep = fg::brep::Sweep::Half;
>       t.angle = kPi;
>       break;
>     case 2:
>       t.st.sweep = fg::brep::Sweep::Major;
>       t.angle = kind % 8 == 2 ? between(rng, 2.0 * kPi - 0.1, 2.0 * kPi - 1e-3)
>                               : between(rng, kPi + 1e-3, 2.0 * kPi - 0.1);
>       break;
>     default:
>       t.st.sweep = fg::brep::Sweep::Full;
>       t.angle = 2.0 * kPi;
>       break;
>   }
>   t.st.d1 = {std::cos(t.u0 + t.angle), std::sin(t.u0 + t.angle)};
>   if (kind % 4 == 1) {
>     t.st.d1 = {-t.st.d0.c, -t.st.d0.s};
>   } else if (kind % 4 == 3) {
>     t.st.d1 = t.st.d0;
>   }
>   return t;
> }
>
> TEST(Bezier, AnEllipseInPiecesIsTheEllipse) {
>   std::mt19937_64 rng(kSeed + 6);
>   const int count = full_tier() ? 4000 : 400;
>   double worst = 0.0;
>   for (int i = 0; i < count; ++i) {
>     const Turn turn = random_turn(rng, i);
>     const fg::brep::Stretch& st = turn.st;
>     PieceCurve pieces;
>     ASSERT_EQ(fg::brep::add_ellipse(st, pieces), nullptr) << "ellipse " << i;
>     ASSERT_EQ(pieces.pieces.size(), i % 4 == 0 || i % 4 == 1 ? 2U : 4U) << "ellipse " << i;
>     const double size = std::max(st.a, st.b);
>     const auto at = [&](double u) {
>       return st.frame.origin + (st.a * std::cos(u)) * st.frame.x +
>              (st.b * std::sin(u)) * st.frame.y;
>     };
>     // Every point of every piece is on the ellipse, and the pieces go round it once, from the
>     // start of the stretch to its end, without ever turning back.
>     double gone = 0.0;
>     double before = turn.u0;
>     for (std::uint32_t k = 0; k < pieces.pieces.size(); ++k) {
>       for (int j = 0; j <= 16; ++j) {
>         const IVec3 got = point_at(pieces, k, Interval(j / 16.0));
>         ASSERT_TRUE(got.is_valid());
>         const Vec3 l = fg::to_local(st.frame, got.mid());
>         const double u = std::atan2(l.y / st.b, l.x / st.a);
>         worst = std::max({worst, std::fabs(std::hypot(l.x / st.a, l.y / st.b) - 1.0),
>                           std::fabs(l.z) / size, rad(got) / size});
>         double step = u - before;
>         step -= 2.0 * kPi * std::round(step / (2.0 * kPi));
>         EXPECT_GE(step, -1e-9) << "ellipse " << i << ", piece " << k;
>         EXPECT_LE(step, 0.5 * kPi / 16.0 * 4.0) << "ellipse " << i << ", piece " << k;
>         gone += step;
>         before = u;
>       }
>     }
>     EXPECT_NEAR(gone, turn.angle, 1e-9) << "ellipse " << i;
>     EXPECT_LE(norm(start_of(pieces).mid() - at(turn.u0)), 1e-11 * size) << "ellipse " << i;
>     EXPECT_LE(norm(end_of(pieces).mid() - at(turn.u0 + turn.angle)), 1e-11 * size)
>         << "ellipse " << i;
>     if (::testing::Test::HasFailure()) {
>       FAIL() << "ellipse " << i;
>     }
>   }
>   std::printf("[ measured ] %d ellipses in pieces: farthest off the ellipse %.3g of its size\n",
>               count, worst);
>   EXPECT_LE(worst, 1e-11);  // as for the pieces of the other curves
> }
>
> // ------------------------------------------------------------------------------- short arcs
> double to_segment(const Vec3& a, const Vec3& b, const Vec3& p) {
>   const Vec3 d = b - a;
>   const double s = std::clamp(dot(p - a, d) / dot(d, d), 0.0, 1.0);
>   return norm(p - (a + s * d));
> }
> // How far a point is from what stands in for a part of a curve.
> double to_stand_in(const fg::brep::ShortArc& arc, const Vec3& p) {
>   if (!(arc.radius > 0.0)) {
>     return to_segment(arc.from, arc.to, p);
>   }
>   const Vec3 v = p - arc.centre;
>   const double h = dot(v, arc.axis);
>   const Vec3 flat = v - h * arc.axis;
>   const bool after = dot(cross(arc.from - arc.centre, flat), arc.axis) >= 0.0;
>   const bool before = dot(cross(flat, arc.to - arc.centre), arc.axis) >= 0.0;
>   if (after && before) {
>     return std::hypot(norm(flat) - arc.radius, h);
>   }
>   return std::min(norm(p - arc.from), norm(p - arc.to));
> }
> Vec3 on_stand_in(const fg::brep::ShortArc& arc, double s) {
>   if (!(arc.radius > 0.0)) {
>     return arc.from + s * (arc.to - arc.from);
>   }
>   const Vec3 r0 = arc.from - arc.centre;
>   const Vec3 r1 = arc.to - arc.centre;
>   const double angle = std::atan2(dot(cross(r0, r1), arc.axis), dot(r0, r1));
>   return arc.centre + std::cos(s * angle) * r0 + std::sin(s * angle) * cross(arc.axis, r0);
> }
>
> // Every point of a part of a curve is within the stated distance of the segment or arc that
> // stands in for it, and every point of that is as near to the part.
> TEST(Bezier, AShortArcStaysWithinItsBound) {
>   std::mt19937_64 rng(kSeed + 7);
>   const int curves = full_tier() ? 1200 : 240;
>   int parts = 0;
>   int proven = 0;
>   int arcs = 0;
>   double used = 0.0;
>   constexpr int kSamples = 64;
>   for (int i = 0; i < curves; ++i) {
>     PieceCurve pieces;
>     double size = 1.0;
>     std::string what = "ellipse";
>     if (i % 6 == 5) {
>       const Turn turn = random_turn(rng, i / 6);
>       ASSERT_EQ(fg::brep::add_ellipse(turn.st, pieces), nullptr);
>       size = std::max(turn.st.a, turn.st.b);
>     } else {
>       const Ref r = curve(rng, i);
>       pieces = r.pieces;
>       size = r.size;
>       what = r.what;
>     }
>     const double near = 1e-10 * size;
>     for (std::uint32_t k = 0; k < pieces.pieces.size(); ++k) {
>       for (int depth = 0; depth <= 7; ++depth) {
>         const double width = std::ldexp(1.0, -depth);
>         const double t0 = width * static_cast<double>(rng() % (1ULL << depth));
>         const double t1 = t0 + width;
>         const double enough = depth % 3 == 0 ? 0.0 : (depth % 3 == 1 ? 1e-6 : 1e-3) * size;
>         const fg::brep::ShortArc arc = short_arc(pieces, k, t0, t1, enough);
>         Vec3 p[kSamples + 1];
>         for (int j = 0; j <= kSamples; ++j) {
>           p[j] = point_at(pieces, k, Interval(t0 + (t1 - t0) * j / kSamples)).mid();
>           EXPECT_TRUE(inflate(IVec3(arc.box), near).contains(p[j])) << what << ": the box";
>         }
>         EXPECT_LE(norm(arc.from - p[0]), near) << what;
>         EXPECT_LE(norm(arc.to - p[kSamples]), near) << what;
>         ++parts;
>         if (!(arc.off < std::numeric_limits<double>::infinity())) {
>           continue;
>         }
>         ++proven;
>         const Vec3 chord = arc.to - arc.from;
>         const double len = norm(chord);
>         ASSERT_GT(len, 0.0) << what;
>         double off = 0.0;
>         double step = 0.0;
>         for (int j = 0; j <= kSamples; ++j) {
>           off = std::max(off, to_stand_in(arc, p[j]));
>           if (j > 0) {
>             // The part never runs at more than the stated angle to the way between its ends.
>             const Vec3 d = p[j] - p[j - 1];
>             step = std::max(step, norm(d));
>             if (norm(d) > 1e-7 * len) {
>               EXPECT_LE(norm(cross(d, chord)), (arc.turn + 1e-3) * dot(d, chord) + 1e-12)
>                   << what << ", piece " << k << " from " << t0 << " to " << t1;
>             }
>           }
>         }
>         EXPECT_LE(off, arc.off + near) << what << ", piece " << k << " from " << t0 << " to " << t1;
>         // The other way round, against the part as its samples joined by straight pieces. What
>         // those cut off the part is small against their length.
>         for (int j = 0; j <= kSamples / 2; ++j) {
>           const Vec3 s = on_stand_in(arc, 2.0 * j / kSamples);
>           double least = std::numeric_limits<double>::infinity();
>           for (int m = 0; m < kSamples; ++m) {
>             least = std::min(least, to_segment(p[m], p[m + 1], s));
>           }
>           EXPECT_LE(least, arc.off + 0.25 * step + near)
>               << what << ", piece " << k << " from " << t0 << " to " << t1;
>         }
>         if (arc.radius > 0.0) {
>           ++arcs;
>           EXPECT_GE(arc.radius, len * (1.0 - 1e-12)) << what;
>           EXPECT_NEAR(norm(arc.axis), 1.0, 1e-12) << what;
>           EXPECT_NEAR(norm(arc.from - arc.centre), arc.radius, 1e-9 * arc.radius) << what;
>           EXPECT_LE(std::fabs(dot(arc.from - arc.centre, arc.axis)), 1e-9 * arc.radius) << what;
>         } else {
>           EXPECT_LE(arc.off, enough) << what;
>         }
>         if (arc.off > 1e-9 * size) {
>           used = std::max(used, off / arc.off);
>         }
>         if (::testing::Test::HasFailure()) {
>           FAIL() << "curve " << i;
>         }
>       }
>     }
>   }
>   std::printf(
>       "[ measured ] %d parts of %d curves: %d with a stand-in (%d arcs), the largest part "
>       "of a stated distance that was needed %.3f\n",
>       parts, curves, proven, arcs, used);
>   EXPECT_GT(proven, parts / 2);
>   EXPECT_GT(arcs, parts / 8);
>   EXPECT_LE(used, 1.0);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Brute_1]] - `contains` [EXTRACTED]
- [[Criterion 30 passes on both compilers with the same numbers 100,000 points on 1,000 curves, widest distance interval 1.24e-9 mm; 104,072 certain crossings, 20.45% of planes with a place left unsure]] - `references` [INFERRED]
- [[Ref]] - `contains` [EXTRACTED]
- [[TEST()_20]] - `contains` [EXTRACTED]
- [[Turn]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[bezier.h]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[brute_nearest()_1]] - `contains` [EXTRACTED]
- [[circle_spline()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[curve()_1]] - `contains` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[hyperbola_ref()]] - `contains` [EXTRACTED]
- [[on_stand_in()]] - `contains` [EXTRACTED]
- [[parabola_ref()]] - `contains` [EXTRACTED]
- [[query_point()]] - `contains` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[random_direction()]] - `contains` [EXTRACTED]
- [[random_frame()_1]] - `contains` [EXTRACTED]
- [[random_spline()]] - `contains` [EXTRACTED]
- [[random_turn()]] - `contains` [EXTRACTED]
- [[sample()]] - `contains` [EXTRACTED]
- [[spline_at()]] - `contains` [EXTRACTED]
- [[spline_ref()]] - `contains` [EXTRACTED]
- [[string_115]] - `imports` [EXTRACTED]
- [[to_segment()]] - `contains` [EXTRACTED]
- [[to_stand_in()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_235