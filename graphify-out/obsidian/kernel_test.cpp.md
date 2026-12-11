---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# kernel_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/kernel_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp) · 654 lines

Recent commits:

- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-05 · `70277d37d` · brep kernel: a ray may start on a surface when the caller asks
- 2026-12-05 · `1e17a5f8c` · brep: the geometry kernel of imported solids (P2 face set, steps 1 and 2)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The geometry kernel of imported solids (P2 specification, section 2.2, steps 1 and 2): the
// nearest point of an edge and of a surface, polynomial roots, and rays against surfaces. Each
// result is compared with a reference that shares no code with it: dense sampling with the
// standard library's sine and cosine, refined by a search, and the P1 distance to a surface.
```

> [!abstract]- Full source (654 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The geometry kernel of imported solids (P2 specification, section 2.2, steps 1 and 2): the
> // nearest point of an edge and of a surface, polynomial roots, and rays against surfaces. Each
> // result is compared with a reference that shares no code with it: dense sampling with the
> // standard library's sine and cosine, refined by a search, and the P1 distance to a surface.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <functional>
> #include <random>
> #include <vector>
>
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/brep/kernel.h"
> #include "prim_support.h"
>
> namespace fg::brep {
> namespace {
>
> using fg::test::between;
> using fg::test::kPi;
> using fg::test::random_point;
>
> // A direction, evenly spread over the sphere.
> Vec3 random_direction(std::mt19937_64& rng) {
>   for (;;) {
>     const Vec3 v{between(rng, -1.0, 1.0), between(rng, -1.0, 1.0), between(rng, -1.0, 1.0)};
>     const double len = norm(v);
>     if (len > 0.1 && len <= 1.0) {
>       return v / len;
>     }
>   }
> }
>
> Frame3 random_frame(std::mt19937_64& rng, double reach) {
>   const Vec3 z = random_direction(rng);
>   const Vec3 x = any_perpendicular(z);
>   return {{between(rng, -reach, reach), between(rng, -reach, reach), between(rng, -reach, reach)},
>           x,
>           cross(z, x),
>           z};
> }
>
> Sweep sweep_of(double span) {
>   if (span >= 2.0 * kPi) {
>     return Sweep::Full;
>   }
>   return span < kPi ? Sweep::Minor : (span > kPi ? Sweep::Major : Sweep::Half);
> }
>
> // A stretch from parameter t0 over `span`, on a line, a circle or an ellipse.
> Stretch make_stretch(CurveKind kind, const Frame3& f, double a, double b, double t0, double span) {
>   Stretch st;
>   st.kind = kind;
>   st.frame = f;
>   st.a = a;
>   st.b = kind == CurveKind::Circle ? a : b;
>   if (kind == CurveKind::Line) {
>     st.t0 = t0;
>     st.t1 = t0 + span;
>     return st;
>   }
>   st.d0 = {std::cos(t0), std::sin(t0)};
>   st.d1 = {std::cos(t0 + span), std::sin(t0 + span)};
>   st.sweep = sweep_of(span);
>   if (st.sweep == Sweep::Full) {
>     st.d1 = st.d0;
>   }
>   return st;
> }
>
> Vec3 at(const Stretch& st, double t) {
>   if (st.kind == CurveKind::Line) {
>     return st.frame.origin + t * st.frame.x;
>   }
>   return st.frame.origin + st.a * std::cos(t) * st.frame.x + st.b * std::sin(t) * st.frame.y;
> }
>
> struct Brute {
>   double distance = 0.0;
>   double t = 0.0;
> };
>
> // The nearest point of the stretch from t0 over span, by sampling and then zooming in on every
> // sample that is lower than its neighbours. An ellipse can have two valleys whose floors differ
> // by less than the samples can tell, so each one is followed to its floor.
> Brute brute_nearest(const Stretch& st, double t0, double span, const Vec3& p, int n = 4000) {
>   const auto f = [&](double t) { return norm(at(st, t) - p); };
>   const double step = span / n;
>   std::vector<double> d(static_cast<std::size_t>(n) + 1);
>   for (int i = 0; i <= n; ++i) {
>     d[static_cast<std::size_t>(i)] = f(t0 + step * i);
>   }
>   Brute best{d[0], t0};
>   for (int i = 0; i <= n; ++i) {
>     const auto k = static_cast<std::size_t>(i);
>     if ((i > 0 && d[k - 1] < d[k]) || (i < n && d[k + 1] < d[k])) {
>       continue;
>     }
>     Brute local{d[k], t0 + step * i};
>     double reach = step;
>     for (int round = 0; round < 8; ++round) {
>       const double lo = std::max(t0, local.t - reach);
>       const double hi = std::min(t0 + span, local.t + reach);
>       for (int j = 0; j <= 200; ++j) {
>         const double t = lo + (hi - lo) * j / 200;
>         if (const double dj = f(t); dj < local.distance) {
>           local = {dj, t};
>         }
>       }
>       reach *= 0.02;
>     }
>     if (local.distance < best.distance) {
>       best = local;
>     }
>   }
>   return best;
> }
>
> struct Case {
>   Stretch st;
>   double t0 = 0.0;
>   double span = 0.0;
> };
>
> Case random_case(std::mt19937_64& rng, CurveKind kind) {
>   const Frame3 f = random_frame(rng, 20.0);
>   const double a = between(rng, 0.5, 15.0);
>   const double b = between(rng, 0.5, 15.0);
>   const double t0 = kind == CurveKind::Line ? between(rng, -20.0, 20.0) : between(rng, -kPi, kPi);
>   double span = kind == CurveKind::Line ? between(rng, 0.1, 40.0) : between(rng, 0.05, 2.0 * kPi);
>   if (kind != CurveKind::Line && rng() % 5 == 0) {
>     span = 2.0 * kPi;
>   }
>   return {make_stretch(kind, f, a, b, t0, span), t0, span};
> }
>
> void expect_nearest(const Case& c, const Vec3& p, double tightness, const char* what,
>                     double point_width = 1e-9, bool one_nearest = true) {
>   const Nearest got = nearest_on(c.st, p);
>   const Brute want = brute_nearest(c.st, c.t0, c.span, p);
>   const double slack = 1e-9 * (1.0 + want.distance);
>   ASSERT_TRUE(got.distance.is_valid()) << what;
>   EXPECT_LE(got.distance.lo(), want.distance + slack) << what;
>   EXPECT_GE(got.distance.hi(), want.distance - slack) << what;
>   EXPECT_LE(got.distance.hi() - got.distance.lo(), tightness) << what;
>   // The point is on the stretch, and no farther away than the upper end says.
>   const Vec3 q = got.point.mid();
>   EXPECT_LE(norm(q - p), got.distance.hi() + slack) << what;
>   EXPECT_LE(brute_nearest(c.st, c.t0, c.span, q).distance, std::max(1e-8, point_width)) << what;
>   EXPECT_LE(rad(got.point), point_width) << what;
>   // Where it lies. At an end the nearest point may sit a rounding step inside the stretch, and
>   // then "inside" is the true answer. Where the curve clearly comes nearer beyond the end, the
>   // end is the nearest point and nothing else may be claimed.
>   ASSERT_NE(got.where, 0) << what;
>   if (!one_nearest) {
>     return;  // on an axis every point is as near, and rounding picks among them
>   }
>   const bool full = c.st.kind != CurveKind::Line && c.st.sweep == Sweep::Full;
>   const double edge = 1e-6 * c.span;
>   const auto beyond = [&](double t) { return norm(at(c.st, t) - p) < want.distance - 1e-6; };
>   if (!full && want.t - c.t0 < edge) {
>     EXPECT_TRUE(got.where & (kStart | kInside)) << what;
>     if (beyond(c.t0 - 0.01 * c.span)) {
>       EXPECT_EQ(got.where, kStart) << what;
>     }
>   } else if (!full && c.t0 + c.span - want.t < edge) {
>     EXPECT_TRUE(got.where & (kEnd | kInside)) << what;
>     if (beyond(c.t0 + 1.01 * c.span)) {
>       EXPECT_EQ(got.where, kEnd) << what;
>     }
>   } else {
>     EXPECT_TRUE(got.where & kInside) << what;
>   }
> }
>
> TEST(Kernel, NearestPointOfASegmentAnArcAndAnEllipticalArc) {
>   std::mt19937_64 rng(20261205);
>   for (const CurveKind kind : {CurveKind::Line, CurveKind::Circle, CurveKind::Ellipse}) {
>     for (int i = 0; i < 300; ++i) {
>       const Case c = random_case(rng, kind);
>       for (int j = 0; j < 12; ++j) {
>         const Vec3 p = c.st.frame.origin + random_point(rng, 30.0);
>         expect_nearest(c, p, 1e-10, to_string(kind));
>         if (::testing::Test::HasFailure()) {
>           FAIL() << "curve " << to_string(kind) << " case " << i << " point " << j;
>         }
>       }
>     }
>   }
> }
>
> TEST(Kernel, NearestPointAtSpecialPositions) {
>   std::mt19937_64 rng(7);
>   for (int i = 0; i < 200; ++i) {
>     const Case circle = random_case(rng, CurveKind::Circle);
>     const Case ellipse = random_case(rng, CurveKind::Ellipse);
>     const Frame3& f = circle.st.frame;
>     const Frame3& g = ellipse.st.frame;
>     const double a = ellipse.st.a;
>     const double b = ellipse.st.b;
>     // On the axis of the circle every point of it is equally near. The exact position cannot be
>     // stated in floating point, so the bound may be as wide as the rounding of the position.
>     expect_nearest(circle, f.origin + between(rng, -9.0, 9.0) * f.z, 1e-9, "circle axis", 1e-9,
>                    false);
>     expect_nearest(circle, f.origin, 1e-9, "circle centre", 1e-9, false);
>     // The ends, a point of the curve, the centre and the centres of curvature of the ellipse.
>     expect_nearest(circle, at(circle.st, circle.t0), 1e-9, "circle start");
>     expect_nearest(circle, at(circle.st, circle.t0 + 0.37 * circle.span), 1e-9, "on the circle");
>     expect_nearest(ellipse, at(ellipse.st, ellipse.t0 + ellipse.span), 1e-9, "ellipse end");
>     expect_nearest(ellipse, at(ellipse.st, ellipse.t0 + 0.61 * ellipse.span), 1e-9, "on ellipse");
>     expect_nearest(ellipse, g.origin, 1e-7, "ellipse centre");
>     // At a centre of curvature three nearest-point candidates run together.
>     expect_nearest(ellipse, g.origin + (a - b * b / a) * g.x, 1e-6, "ellipse cusp x", 1e-2);
>     expect_nearest(ellipse, g.origin + (b - a * a / b) * g.y, 1e-6, "ellipse cusp y", 1e-2);
>     expect_nearest(ellipse, g.origin + between(rng, -9.0, 9.0) * g.z, 1e-7, "ellipse axis");
>     if (::testing::Test::HasFailure()) {
>       FAIL() << "case " << i;
>     }
>   }
> }
>
> TEST(Kernel, TheBoxOfAStretchHoldsItAndIsNoBoxOfTheWholeCurve) {
>   std::mt19937_64 rng(12);
>   for (const CurveKind kind : {CurveKind::Line, CurveKind::Circle, CurveKind::Ellipse}) {
>     for (int i = 0; i < 500; ++i) {
>       const Case c = random_case(rng, kind);
>       const fg::Box3 box = fg::brep::stretch_box(c.st);
>       for (int j = 0; j <= 200; ++j) {
>         const Vec3 p = at(c.st, c.t0 + c.span * j / 200);
>         const double out = std::max({box.lo.x - p.x, p.x - box.hi.x, box.lo.y - p.y, p.y - box.hi.y,
>                                      box.lo.z - p.z, p.z - box.hi.z});
>         ASSERT_LE(out, 1e-12) << to_string(kind) << " case " << i;
>       }
>     }
>   }
>   // A wall with a little draft cuts a round post: 40 mm of an ellipse 3.5 m long.
>   const Stretch st = make_stretch(CurveKind::Ellipse, Frame3{}, 1756.0, 34.0, 2.43, 0.03);
>   const fg::Box3 box = fg::brep::stretch_box(st);
>   EXPECT_LT(norm(box.hi - box.lo), 1.1 * norm(at(st, 2.46) - at(st, 2.43)));
> }
>
> TEST(Kernel, ADirectionIsOnAStretchOrNot) {
>   std::mt19937_64 rng(11);
>   int yes = 0;
>   int no = 0;
>   for (int i = 0; i < 20000; ++i) {
>     const double t0 = between(rng, -kPi, kPi);
>     const double span = between(rng, 0.01, 2.0 * kPi - 0.01);
>     const Stretch st = make_stretch(CurveKind::Circle, Frame3{}, 1.0, 1.0, t0, span);
>     const double u = between(rng, 0.0, 2.0 * kPi);
>     const double len = between(rng, 0.1, 9.0);
>     const Tri got =
>         on_stretch(st, Interval(len * std::cos(t0 + u)), Interval(len * std::sin(t0 + u)));
>     const double margin = 1e-9;
>     if (u < span - margin && u > margin) {
>       EXPECT_EQ(got, Tri::Yes) << "t0 " << t0 << " span " << span << " u " << u;
>       ++yes;
>     } else if (u > span + margin && u < 2.0 * kPi - margin) {
>       EXPECT_EQ(got, Tri::No) << "t0 " << t0 << " span " << span << " u " << u;
>       ++no;
>     }
>   }
>   EXPECT_GT(yes, 5000);
>   EXPECT_GT(no, 5000);
>   // The ends themselves cannot be told, and nothing is claimed there.
>   const Stretch st = make_stretch(CurveKind::Circle, Frame3{}, 1.0, 1.0, 0.0, 1.0);
>   EXPECT_EQ(on_stretch(st, Interval(1.0), Interval(0.0)), Tri::Maybe);
> }
>
> double poly(const std::vector<double>& c, double x) {
>   double v = 0.0;
>   for (std::size_t i = c.size(); i-- > 0;) {
>     v = v * x + c[i];
>   }
>   return v;
> }
>
> TEST(Kernel, RootsOfAPolynomialAreAllEnclosed) {
>   std::mt19937_64 rng(3);
>   std::vector<Root> found;
>   // Hand cases: a simple root, a double root, none, and three in a row.
>   const Interval two[] = {Interval(-2.0), Interval(0.0), Interval(1.0)};
>   roots(two, 0.0, 2.0, found);
>   ASSERT_EQ(found.size(), 1U);
>   EXPECT_TRUE(found[0].simple);
>   EXPECT_TRUE(found[0].x.contains(std::sqrt(2.0)));
>   EXPECT_LE(found[0].x.hi() - found[0].x.lo(), 1e-14);
>
>   const Interval twice[] = {Interval(1.0), Interval(-2.0), Interval(1.0)};  // (x - 1)^2
>   roots(twice, -3.0, 3.0, found);
>   ASSERT_FALSE(found.empty());
>   bool holds_one = false;
>   for (const Root& r : found) {
>     EXPECT_FALSE(r.simple);
>     holds_one = holds_one || r.x.contains(1.0);
>   }
>   EXPECT_TRUE(holds_one);
>
>   const Interval none[] = {Interval(1.0), Interval(0.0), Interval(1.0)};
>   roots(none, -5.0, 5.0, found);
>   EXPECT_TRUE(found.empty());
>
>   // Random quartics built from their roots: every real root in range is inside an interval, and
>   // an interval marked simple holds exactly one.
>   for (int i = 0; i < 2000; ++i) {
>     std::vector<double> want;
>     std::vector<double> c{between(rng, 0.5, 2.0)};
>     const int n = 1 + static_cast<int>(rng() % 4);
>     for (int k = 0; k < n; ++k) {
>       const double r = between(rng, -1.5, 1.5);
>       want.push_back(r);
>       std::vector<double> next(c.size() + 1, 0.0);
>       for (std::size_t j = 0; j < c.size(); ++j) {
>         next[j + 1] += c[j];
>         next[j] -= r * c[j];
>       }
>       c = next;
>     }
>     std::vector<Interval> ci(c.begin(), c.end());
>     // The coefficients were rounded, so each is known only to a few steps.
>     for (Interval& v : ci) {
>       const double e = 8.0 * std::numeric_limits<double>::epsilon() * (1.0 + std::fabs(v.mid()));
>       v = Interval(v.lo() - e, v.hi() + e);
>     }
>     roots(ci, -1.0, 1.0, found);
>     for (const double r : want) {
>       if (r < -1.0 || r > 1.0) {
>         continue;
>       }
>       bool inside = false;
>       for (const Root& f : found) {
>         inside = inside || (f.x.lo() - 1e-9 <= r && r <= f.x.hi() + 1e-9);
>       }
>       EXPECT_TRUE(inside) << "root " << r << " of case " << i;
>     }
>     for (const Root& f : found) {
>       EXPECT_GE(f.x.lo(), -1.0);
>       EXPECT_LE(f.x.hi(), 1.0);
>       if (f.simple) {
>         EXPECT_LT(poly(c, f.x.lo() - 1e-7) * poly(c, f.x.hi() + 1e-7), 0.0) << "case " << i;
>         EXPECT_LE(f.x.hi() - f.x.lo(), 1e-9) << "case " << i;
>       }
>     }
>     if (::testing::Test::HasFailure()) {
>       FAIL() << "case " << i;
>     }
>   }
> }
>
> // --- surfaces ---------------------------------------------------------------------------------
>
> Surface random_surface(std::mt19937_64& rng, SurfaceKind kind) {
>   Surface s;
>   s.kind = kind;
>   s.frame = random_frame(rng, 20.0);
>   const double r = between(rng, 0.5, 12.0);
>   switch (kind) {
>     case SurfaceKind::Cone:
>       s.params = {r, between(rng, 0.1, 1.3), 0.0, 0.0};
>       break;
>     case SurfaceKind::Torus:
>       s.params = {r + between(rng, 0.5, 15.0), r, 0.0, 0.0};
>       break;
>     default:
>       s.params = {r, 0.0, 0.0, 0.0};
>       break;
>   }
>   return s;
> }
>
> // An implicit function of the surface: zero on it, positive on the side the normal points to.
> double implicit(const SurfaceGeom& g, const Vec3& p) {
>   const Vec3 l = to_local(g.frame, p);
>   const double rho = std::sqrt(l.x * l.x + l.y * l.y);
>   switch (g.kind) {
>     case SurfaceKind::Plane:
>       return l.z;
>     case SurfaceKind::Sphere:
>       return norm(l) - g.r;
>     case SurfaceKind::Cylinder:
>       return rho - g.r;
>     case SurfaceKind::Cone:
>       return rho - std::max(g.r + g.k * l.z, 0.0);
>     default:
>       return std::sqrt((rho - g.big) * (rho - g.big) + l.z * l.z) - g.r;
>   }
> }
>
> // The distance to the half of a cone that widens along its axis: in the half plane through the
> // axis it is a ray from the apex, and the nearest point is the foot of the perpendicular or
> // the apex.
> double cone_distance(const SurfaceGeom& g, const Vec3& p) {
>   const Vec3 l = to_local(g.frame, p);
>   const double rho = std::sqrt(l.x * l.x + l.y * l.y);
>   const double up = l.z + g.r / g.k;
>   const double len = std::sqrt(1.0 + g.k * g.k);
>   const double along = std::max(0.0, (rho * g.k + up) / len);
>   return std::hypot(rho - along * g.k / len, up - along / len);
> }
>
> const SurfaceKind kExact[] = {SurfaceKind::Plane, SurfaceKind::Cylinder, SurfaceKind::Cone,
>                               SurfaceKind::Sphere, SurfaceKind::Torus};
>
> void expect_foot(const Surface& s, const SurfaceGeom& g, const Vec3& p, double tightness,
>                  const char* what) {
>   const Foot got = foot(g, p);
>   // The cone of the model has two halves and the P1 distance measures to both. The kernel keeps
>   // the half that widens along the axis, so the two agree only where that half is the nearer.
>   const bool cone = g.kind == SurfaceKind::Cone;
>   const bool other_half = cone && to_local(g.frame, p).z < -g.r / g.k;
>   const double slack = 1e-9 * (1.0 + norm(p - g.frame.origin));
>   ASSERT_TRUE(got.distance.is_valid()) << what;
>   for (const double want : {cone ? cone_distance(g, p) : distance_to(s, p),
>                             other_half ? cone_distance(g, p) : distance_to(s, p)}) {
>     EXPECT_LE(got.distance.lo(), want + slack) << what;
>     EXPECT_GE(got.distance.hi(), want - slack) << what;
>   }
>   EXPECT_LE(got.distance.hi() - got.distance.lo(), tightness) << what;
>   const Vec3 q = got.point.mid();
>   EXPECT_LE(std::fabs(implicit(g, q)), 1e-9) << what;
>   EXPECT_LE(norm(q - p), got.distance.hi() + slack) << what;
>   EXPECT_GE(norm(q - p), got.distance.lo() - slack) << what;
>   // The side agrees with the implicit function wherever it is decided.
>   const double f = implicit(g, p);
>   if (got.side.lo() > 0.0) {
>     EXPECT_GT(f, -slack) << what;
>   }
>   if (got.side.hi() < 0.0) {
>     EXPECT_LT(f, slack) << what;
>   }
>   EXPECT_LE(std::fabs(std::fabs(got.side.mid()) - got.distance.mid()), tightness + slack) << what;
>   // The normal has length one, and away from the apex the point is p moved back along it.
>   const Vec3 n = got.normal.mid();
>   EXPECT_NEAR(norm(n), 1.0, 1e-9) << what;
>   if (!got.apex && tightness <= 1e-9) {
>     EXPECT_LE(norm(q + got.side.mid() * n - p), 1e-8 * (1.0 + got.distance.mid())) << what;
>   }
> }
>
> TEST(Kernel, FootPointsOfTheFiveSurfaces) {
>   std::mt19937_64 rng(20261206);
>   for (const SurfaceKind kind : kExact) {
>     for (int i = 0; i < 300; ++i) {
>       const Surface s = random_surface(rng, kind);
>       SurfaceGeom g;
>       ASSERT_TRUE(prepare(s, g));
>       for (int j = 0; j < 12; ++j) {
>         const Vec3 p = s.frame.origin + random_point(rng, 40.0);
>         expect_foot(s, g, p, 1e-10, to_string(kind));
>         if (::testing::Test::HasFailure()) {
>           FAIL() << to_string(kind) << " case " << i << " point " << j;
>         }
>       }
>     }
>   }
> }
>
> TEST(Kernel, FootPointsAtSpecialPositions) {
>   std::mt19937_64 rng(5);
>   for (const SurfaceKind kind : kExact) {
>     for (int i = 0; i < 100; ++i) {
>       const Surface s = random_surface(rng, kind);
>       SurfaceGeom g;
>       ASSERT_TRUE(prepare(s, g));
>       const Frame3& f = s.frame;
>       const double h = between(rng, -9.0, 9.0);
>       // The centre and points of the axis. A family of nearest points starts here, and the
>       // position itself is only known to rounding, so the bound may be that wide.
>       expect_foot(s, g, f.origin, 1e-8, "origin");
>       expect_foot(s, g, f.origin + h * f.z, 1e-8, "axis");
>       if (kind == SurfaceKind::Cone) {
>         const Vec3 apex = f.origin + (-g.r / g.k) * f.z;
>         expect_foot(s, g, apex, 1e-8, "apex");
>         expect_foot(s, g, apex - 3.0 * f.z, 1e-8, "beyond the apex");
>         EXPECT_TRUE(foot(g, apex - 3.0 * f.z).apex);
>         expect_foot(s, g, apex - 3.0 * f.z + 0.5 * f.x, 1e-8, "beside the axis beyond the apex");
>       }
>       if (kind == SurfaceKind::Torus) {
>         expect_foot(s, g, f.origin + g.big * f.x, 1e-8, "centre circle");
>         expect_foot(s, g, f.origin + (g.big + g.r) * f.y, 1e-8, "on the torus");
>       }
>       // A point of the surface: distance zero within rounding.
>       const Foot on = foot(g, foot(g, f.origin + random_point(rng, 30.0)).point.mid());
>       EXPECT_LE(on.distance.hi(), 1e-9);
>       if (::testing::Test::HasFailure()) {
>         FAIL() << to_string(kind) << " case " << i;
>       }
>     }
>   }
> }
>
> TEST(Kernel, NormalsAtSurfacePoints) {
>   std::mt19937_64 rng(9);
>   for (const SurfaceKind kind : kExact) {
>     for (int i = 0; i < 200; ++i) {
>       const Surface s = random_surface(rng, kind);
>       SurfaceGeom g;
>       ASSERT_TRUE(prepare(s, g));
>       const Foot at_p = foot(g, s.frame.origin + random_point(rng, 30.0));
>       if (at_p.apex) {
>         continue;
>       }
>       IVec3 n;
>       ASSERT_TRUE(normal_at(g, at_p.point, n)) << to_string(kind);
>       EXPECT_LE(norm(n.mid() - at_p.normal.mid()), 1e-9) << to_string(kind);
>       // The implicit function grows along the normal.
>       const Vec3 q = at_p.point.mid();
>       EXPECT_GT(implicit(g, q + 1e-4 * n.mid()), implicit(g, q - 1e-4 * n.mid()));
>     }
>   }
>   // Where there is no normal, none is made up.
>   SurfaceGeom g;
>   Surface s;
>   s.kind = SurfaceKind::Cylinder;
>   s.params = {3.0, 0.0, 0.0, 0.0};
>   ASSERT_TRUE(prepare(s, g));
>   IVec3 n;
>   EXPECT_FALSE(normal_at(g, IVec3(Vec3{0.0, 0.0, 2.0}), n));
>   EXPECT_TRUE(normal_at(g, IVec3(Vec3{3.0, 0.0, 2.0}), n));
> }
>
> TEST(Kernel, RaysCrossSurfacesWhereTheImplicitFunctionChangesSign) {
>   std::mt19937_64 rng(20261207);
>   std::vector<Interval> hits;
>   int placed = 0;
>   int total = 0;
>   for (const SurfaceKind kind : kExact) {
>     for (int i = 0; i < 400; ++i) {
>       const Surface s = random_surface(rng, kind);
>       SurfaceGeom g;
>       ASSERT_TRUE(prepare(s, g));
>       const Vec3 p = s.frame.origin + random_point(rng, 30.0);
>       const Vec3 d = random_direction(rng);
>       ++total;
>       if (!ray_hits(g, p, d, hits)) {
>         continue;
>       }
>       ++placed;
>       // Every crossing is a point of the surface.
>       for (const Interval& t : hits) {
>         EXPECT_GT(t.lo(), 0.0);
>         EXPECT_LE(std::fabs(implicit(g, p + t.mid() * d)), 1e-7) << to_string(kind);
>         EXPECT_LE(t.hi() - t.lo(), 1e-8 * (1.0 + t.mid())) << to_string(kind);
>       }
>       // And marching along the ray finds the same number of sign changes.
>       const double reach = 200.0;
>       const int steps = 40000;
>       int changes = 0;
>       double before = implicit(g, p);
>       for (int k = 1; k <= steps; ++k) {
>         const double now = implicit(g, p + (reach * k / steps) * d);
>         if ((now > 0.0) != (before > 0.0)) {
>           ++changes;
>         }
>         before = now;
>       }
>       int within = 0;
>       for (const Interval& t : hits) {
>         within += t.mid() < reach ? 1 : 0;
>       }
>       EXPECT_EQ(within, changes) << to_string(kind) << " case " << i;
>       if (::testing::Test::HasFailure()) {
>         FAIL() << to_string(kind) << " case " << i;
>       }
>     }
>   }
>   // A random ray almost never touches a surface, so almost every one can be placed.
>   EXPECT_GT(placed, total * 95 / 100);
>   // A ray that only touches is refused instead of guessed.
>   SurfaceGeom ball;
>   Surface s;
>   s.kind = SurfaceKind::Sphere;
>   s.params = {5.0, 0.0, 0.0, 0.0};
>   ASSERT_TRUE(prepare(s, ball));
>   EXPECT_FALSE(ray_hits(ball, {-20.0, 5.0, 0.0}, {1.0, 0.0, 0.0}, hits));
>   EXPECT_FALSE(ray_hits(ball, {5.0, 0.0, 0.0}, {0.0, 0.0, 1.0}, hits));
>   ASSERT_TRUE(ray_hits(ball, {-20.0, 3.0, 0.0}, {1.0, 0.0, 0.0}, hits));
>   ASSERT_EQ(hits.size(), 2U);
>   EXPECT_TRUE(hits[0].contains(16.0) || hits[1].contains(16.0));
>   EXPECT_TRUE(hits[0].contains(24.0) || hits[1].contains(24.0));
> }
>
> // A ray that starts on a surface is refused, unless the caller asks to be told: then the
> // crossing at the start is reported and left out of the list, and what it means is the caller's
> // to decide (the face set looks at the face there).
> TEST(Kernel, ARayMayStartOnASurfaceWhenTheCallerAsks) {
>   const auto surface = [](SurfaceKind kind, double a, double b) {
>     Surface s;
>     s.kind = kind;
>     s.params = {a, b, 0.0, 0.0};
>     SurfaceGeom g;
>     EXPECT_TRUE(prepare(s, g));
>     return g;
>   };
>   struct Case {
>     const char* what;
>     SurfaceGeom g;
>     Vec3 p, d;
>     std::vector<double> later;  // the crossings after the start
>   };
>   const SurfaceGeom plane = surface(SurfaceKind::Plane, 0.0, 0.0);
>   const SurfaceGeom ball = surface(SurfaceKind::Sphere, 5.0, 0.0);
>   const SurfaceGeom tube = surface(SurfaceKind::Cylinder, 5.0, 0.0);
>   const SurfaceGeom cone = surface(SurfaceKind::Cone, 2.0, std::atan(0.5));
>   const std::vector<Case> cases = {
>       {"plane, upwards", plane, {1.0, 2.0, 0.0}, {0.6, 0.0, 0.8}, {}},
>       {"plane, downwards", plane, {1.0, 2.0, 0.0}, {0.6, 0.0, -0.8}, {}},
>       {"sphere, inwards", ball, {3.0, 0.0, 4.0}, {-0.6, 0.0, -0.8}, {10.0}},
>       {"sphere, outwards", ball, {3.0, 0.0, 4.0}, {0.6, 0.0, 0.8}, {}},
>       {"cylinder, inwards", tube, {3.0, 4.0, 7.0}, {-0.6, -0.8, 0.0}, {10.0}},
>       {"cylinder, outwards", tube, {3.0, 4.0, 7.0}, {0.6, 0.8, 0.0}, {}},
>       {"cone, inwards", cone, {2.0, 0.0, 0.0}, {-1.0, 0.0, 0.0}, {4.0}},
>       {"cone, outwards", cone, {2.0, 0.0, 0.0}, {1.0, 0.0, 0.0}, {}},
>   };
>   std::vector<Interval> hits;
>   for (const Case& c : cases) {
>     EXPECT_FALSE(ray_hits(c.g, c.p, c.d, hits)) << c.what;
>     bool starts_on = false;
>     ASSERT_TRUE(ray_hits(c.g, c.p, c.d, hits, &starts_on)) << c.what;
>     EXPECT_TRUE(starts_on) << c.what;
>     ASSERT_EQ(hits.size(), c.later.size()) << c.what;
>     for (std::size_t i = 0; i < hits.size(); ++i) {
>       EXPECT_TRUE(hits[i].contains(c.later[i])) << c.what;
>       EXPECT_GT(hits[i].lo(), 0.0) << c.what;
>       EXPECT_LE(hits[i].hi() - hits[i].lo(), 1e-9) << c.what;
>     }
>   }
>   // Away from the surface nothing changes: the flag stays down and the crossings are the same.
>   std::vector<Interval> plain;
>   bool starts_on = true;
>   ASSERT_TRUE(ray_hits(ball, {-20.0, 3.0, 0.0}, {1.0, 0.0, 0.0}, plain));
>   ASSERT_TRUE(ray_hits(ball, {-20.0, 3.0, 0.0}, {1.0, 0.0, 0.0}, hits, &starts_on));
>   EXPECT_FALSE(starts_on);
>   ASSERT_EQ(hits.size(), plain.size());
>   for (std::size_t i = 0; i < hits.size(); ++i) {
>     EXPECT_EQ(hits[i].lo(), plain[i].lo());
>     EXPECT_EQ(hits[i].hi(), plain[i].hi());
>   }
>   // A ray that touches the surface where it starts is still refused: the crossing cannot be
>   // counted.
>   EXPECT_FALSE(ray_hits(ball, {3.0, 0.0, 4.0}, {0.0, 1.0, 0.0}, hits, &starts_on));
>   EXPECT_FALSE(ray_hits(plane, {1.0, 2.0, 0.0}, {1.0, 0.0, 0.0}, hits, &starts_on));
>   // And on a torus a start on the surface is refused as before, with the flag down.
>   const SurfaceGeom ring = surface(SurfaceKind::Torus, 10.0, 2.0);
>   starts_on = true;
>   EXPECT_FALSE(ray_hits(ring, {12.0, 0.0, 0.0}, {-1.0, 0.0, 0.0}, hits, &starts_on));
>   EXPECT_FALSE(starts_on);
> }
>
> }  // namespace
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[Brute]] - `contains` [EXTRACTED]
- [[Case_4]] - `contains` [EXTRACTED]
- [[TEST()_21]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[at()_2]] - `contains` [EXTRACTED]
- [[brute_nearest()_1]] - `contains` [EXTRACTED]
- [[check_4]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cone_distance()]] - `contains` [EXTRACTED]
- [[expect_foot()]] - `contains` [EXTRACTED]
- [[expect_nearest()]] - `contains` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[implicit()]] - `contains` [EXTRACTED]
- [[kernel.h]] - `imports` [EXTRACTED]
- [[make_stretch()_1]] - `contains` [EXTRACTED]
- [[poly()]] - `contains` [EXTRACTED]
- [[prim_support.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[random_case()]] - `contains` [EXTRACTED]
- [[random_direction()_1]] - `contains` [EXTRACTED]
- [[random_frame()_2]] - `contains` [EXTRACTED]
- [[random_surface()]] - `contains` [EXTRACTED]
- [[sweep_of()_1]] - `contains` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225