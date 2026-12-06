---
source_file: "tests/prim_test.cpp"
type: "code"
community: "Expected Face Loops"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Face_Loops
---

# prim_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/prim_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_test.cpp) · 403 lines

Recent commits:

- 2026-12-05 · `4d5efea3` · tests: the primitive test helpers move into a shared header
- 2026-12-05 · `1a50aae7` · prim: the seven primitives (P2 criterion 2)

Opening comment:

```cpp
// Tests for the primitive kernels (P2 criterion 2): values against hand-computed numbers and
// against a brute-force search over the surface, the sign against each shape's definition, the
// closest point, the gradient, face numbers, ranges, special positions and the size checks.
```

> [!abstract]- Full source (403 lines)
> ```cpp
> // Tests for the primitive kernels (P2 criterion 2): values against hand-computed numbers and
> // against a brute-force search over the surface, the sign against each shape's definition, the
> // closest point, the gradient, face numbers, ranges, special positions and the size checks.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <cstdint>
> #include <functional>
> #include <random>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/prim/kernels.h"
> #include "fieldgeom/prim/primitive.h"
> #include "prim_support.h"
>
> namespace {
>
> using fg::Box3;
> using fg::Interval;
> using fg::IVec3;
> using fg::Vec3;
> using fg::prim::Params;
> using fg::prim::Sample;
> using fg::prim::Shape;
> using namespace fg::test;
>
> constexpr std::uint64_t kSeed = 0x5eed'2a02;
>
> struct Hand {
>   Shape shape;
>   Params k;
>   Vec3 p;
>   double value;
> };
>
> TEST(Prim, HandComputedValues) {
>   const Hand hands[] = {
>       {Shape::Plane, {1, 2, -2, 6}, {0, 0, 0}, -2},
>       {Shape::Plane, {1, 2, -2, 6}, {3, 3, 0}, 1},
>       {Shape::Sphere, {2}, {5, 0, 0}, 3},
>       {Shape::Sphere, {2}, {0, 0, 0}, -2},
>       {Shape::Sphere, {2}, {0, 1, 0}, -1},
>       {Shape::Box, {1, 2, 3}, {4, 0, 0}, 3},
>       {Shape::Box, {1, 2, 3}, {4, 6, 0}, 5},    // an edge: 3, 4, 5
>       {Shape::Box, {1, 2, 3}, {4, 6, 15}, 13},  // a corner: 3, 4, 12, 13
>       {Shape::Box, {1, 2, 3}, {0, 0, 0}, -1},
>       {Shape::Box, {1, 2, 3}, {0.5, 0, 0}, -0.5},
>       {Shape::Box, {1, 2, 3}, {0, 1.75, 2.5}, -0.25},
>       {Shape::Cylinder, {3, 4}, {8, 0, 0}, 5},
>       {Shape::Cylinder, {3, 4}, {0, 0, 10}, 6},
>       {Shape::Cylinder, {3, 4}, {6, 0, 8}, 5},  // the rim: 3, 4, 5
>       {Shape::Cylinder, {3, 4}, {0, 0, 0}, -3},
>       {Shape::Cylinder, {3, 4}, {0, 0, 3.5}, -0.5},
>       {Shape::Cylinder, {3, 4}, {0, 2, 0}, -1},
>       {Shape::Capsule, {1, 2}, {4, 0, 0}, 3},
>       {Shape::Capsule, {1, 2}, {0, 0, 6}, 3},
>       {Shape::Capsule, {1, 2}, {3, 0, 6}, 4},  // 3, 4, 5 from the end of the segment
>       {Shape::Capsule, {1, 2}, {0, 0, 0}, -1},
>       // A cone with its tip at (0, 0, 2): the side runs from (3, -2) to (0, 2), length 5.
>       {Shape::Cone, {3, 0, 2}, {0, 0, 7}, 5},   // straight above the tip
>       {Shape::Cone, {3, 0, 2}, {0, 0, -5}, 3},  // below the base
>       {Shape::Cone, {3, 0, 2}, {0, 0, -1.5}, -0.5},
>       {Shape::Cone, {3, 0, 2}, {0, 0, 0}, -1.2},  // the side is nearer than the base
>       {Shape::Cone, {3, 0, 2}, {7, 0, 1}, 5},     // straight out from the base rim
>       {Shape::Cone, {3, 0, 2}, {5.5, 0, 3}, 5},   // straight out from the middle of the side
>       // A cone cut off at both ends: the side runs from (1, -2) to (4, 2), length 5.
>       {Shape::Cone, {1, 4, 2}, {6.5, 0, -3}, 5},
>       {Shape::Cone, {1, 4, 2}, {0, 0, 1}, -1},
>       {Shape::Cone, {1, 4, 2}, {0, 0, 0}, -2},
>       {Shape::Torus, {5, 2}, {10, 0, 0}, 3},
>       {Shape::Torus, {5, 2}, {0, 0, 0}, 3},
>       {Shape::Torus, {5, 2}, {5, 0, 0}, -2},
>       {Shape::Torus, {5, 2}, {5, 0, 1}, -1},
>       {Shape::Torus, {5, 2}, {0, 5, 6}, 4},
>   };
>   for (const Hand& h : hands) {
>     const Interval v = fg::prim::eval(h.shape, h.k, IVec3(h.p)).value;
>     EXPECT_TRUE(v.contains(h.value))
>         << fg::prim::name(h.shape) << " at (" << h.p.x << ", " << h.p.y << ", " << h.p.z
>         << "): expected " << h.value << ", got [" << v.lo() << ", " << v.hi() << "]";
>     EXPECT_LE(width(v), 1e-13);
>   }
> }
>
> TEST(Prim, SignAgreesWithTheDefinitionOfEachShape) {
>   std::mt19937_64 rng(kSeed);
>   for (const Case& c : cases()) {
>     int inside_count = 0;
>     for (const Vec3& p : query_points(c, rng, 4000)) {
>       const Interval v = at(c, p).value;
>       if (std::fabs(v.mid()) < 1e-9) {
>         continue;  // too close to the surface for the plain test above to be trusted
>       }
>       ASSERT_EQ(v.mid() < 0.0, inside(c, p)) << label(c);
>       ASSERT_TRUE(v.hi() < 0.0 || v.lo() > 0.0) << label(c);
>       inside_count += v.mid() < 0.0 ? 1 : 0;
>     }
>     EXPECT_GT(inside_count, 50) << label(c) << ": the test must reach the inside";
>   }
> }
>
> TEST(Prim, ValueIsTheDistanceToTheNearestSurfacePoint) {
>   std::mt19937_64 rng(kSeed + 1);
>   for (const Case& c : cases()) {
>     if (c.shape == Shape::Plane) {
>       continue;  // unbounded: covered by the hand values and the closest-point test
>     }
>     const Cloud cloud = sample_surface(c, 160);
>     for (const Vec3& p : query_points(c, rng, 150)) {
>       const double d = std::fabs(at(c, p).value.mid());
>       const double brute = nearest(cloud, p);
>       ASSERT_LE(d, brute + 1e-9) << label(c);
>       ASSERT_LE(brute, d + cloud.cover + 1e-9) << label(c);
>     }
>   }
> }
>
> TEST(Prim, ConeTipAgainstBruteForce) {
>   std::mt19937_64 rng(kSeed + 2);
>   for (const Case& c :
>        {Case{Shape::Cone, {0.3, 0, 0.2}, 0.3}, Case{Shape::Cone, {0, 0.3, 0.2}, 0.3},
>         Case{Shape::Cone, {0.02, 0, 0.3}, 0.3}}) {
>     const Cloud cloud = sample_surface(c, 400);
>     const double tip_z = c.k[0] == 0.0 ? -c.k[2] : c.k[2];
>     for (int i = 0; i < 400; ++i) {
>       Vec3 p = Vec3{0, 0, tip_z} + random_point(rng, 0.1);
>       if (i % 8 == 0) {
>         p.x = p.y = 0.0;  // on the axis, above or below the tip
>       }
>       const Sample s = at(c, p);
>       const double d = std::fabs(s.value.mid());
>       const double brute = nearest(cloud, p);
>       ASSERT_LE(d, brute + 1e-9) << label(c);
>       ASSERT_LE(brute, d + cloud.cover + 1e-9) << label(c);
>       ASSERT_EQ(s.value.mid() < 0.0, inside(c, p)) << label(c);
>       ASSERT_EQ(s.face, 0U) << "a tip is part of the side, never a cap";
>     }
>     // Beyond the tip on the axis, the tip itself is the nearest point.
>     const double out = c.k[0] == 0.0 ? -1.0 : 1.0;
>     const Sample s = at(c, {0, 0, tip_z + out * 0.125});
>     EXPECT_NEAR(s.value.mid(), 0.125, 1e-15);
>     EXPECT_NEAR(fg::norm(s.closest.mid() - Vec3{0, 0, tip_z}), 0.0, 1e-15);
>   }
> }
>
> TEST(Prim, ClosestPointIsOnTheSurfaceAtTheStatedDistance) {
>   std::mt19937_64 rng(kSeed + 3);
>   for (const Case& c : cases()) {
>     for (const Vec3& p : query_points(c, rng, 3000)) {
>       // Once as an exact point, once as a point known only to within 1e-13.
>       for (const IVec3& query : {IVec3(p), fg::inflate(IVec3(p), 1e-13)}) {
>         const Sample s = fg::prim::eval(c.shape, c.k, query);
>         ASSERT_TRUE(s.value.is_valid()) << label(c);
>         ASSERT_LE(width(s.value), 1e-11) << label(c);
>         ASSERT_LE(fg::rad(s.closest), 1e-11) << label(c);
>         // The box holds a point where the distance is exactly 0, so its range must include 0.
>         ASSERT_TRUE(fg::prim::range(c.shape, c.k, s.closest).contains(0.0)) << label(c);
>         ASSERT_NEAR(fg::norm(p - s.closest.mid()), std::fabs(s.value.mid()), 1e-11) << label(c);
>         ASSERT_LT(s.face, static_cast<std::uint32_t>(fg::prim::face_count(c.shape)));
>       }
>       // A wider query contains the narrower one's answer.
>       ASSERT_TRUE(
>           fg::prim::range(c.shape, c.k, fg::inflate(IVec3(p), 1e-13)).contains(at(c, p).value))
>           << label(c);
>     }
>   }
> }
>
> TEST(Prim, BoundsContainTheSurface) {
>   std::mt19937_64 rng(kSeed + 4);
>   for (const Case& c : cases()) {
>     const Box3 b = fg::prim::bounds(c.shape, c.k);
>     EXPECT_EQ(b.is_finite(), c.shape != Shape::Plane) << label(c);
>     const IVec3 grown = fg::inflate(IVec3(b), 1e-12);
>     for (const Vec3& p : query_points(c, rng, 2000)) {
>       ASSERT_TRUE(c.shape == Shape::Plane || grown.contains(at(c, p).closest.mid())) << label(c);
>     }
>     // Outside the box the distance to the box is a lower bound on the distance to the shape.
>     if (b.is_finite()) {
>       for (int i = 0; i < 500; ++i) {
>         const Vec3 p = random_point(rng, 3 * c.size);
>         const Vec3 gap{std::max({b.lo.x - p.x, p.x - b.hi.x, 0.0}),
>                        std::max({b.lo.y - p.y, p.y - b.hi.y, 0.0}),
>                        std::max({b.lo.z - p.z, p.z - b.hi.z, 0.0})};
>         if (fg::norm(gap) > 0.0) {
>           ASSERT_GE(at(c, p).value.hi() + 1e-12, fg::norm(gap)) << label(c);
>         }
>       }
>     }
>   }
> }
>
> TEST(Prim, GradientMatchesCentralDifferences) {
>   std::mt19937_64 rng(kSeed + 5);
>   const double e = 1e-5;
>   for (const Case& c : cases()) {
>     int smooth = 0;
>     int total = 0;
>     for (int i = 0; i < 2000; ++i) {
>       const Vec3 p = random_point(rng, 1.5 * c.size);
>       const Vec3 g = at(c, p).gradient;
>       ASSERT_NEAR(fg::norm(g), 1.0, 1e-9) << label(c);
>       const auto f = [&](Vec3 q) { return at(c, q).value.mid(); };
>       const Vec3 fd{(f(p + Vec3{e, 0, 0}) - f(p - Vec3{e, 0, 0})) / (2 * e),
>                     (f(p + Vec3{0, e, 0}) - f(p - Vec3{0, e, 0})) / (2 * e),
>                     (f(p + Vec3{0, 0, e}) - f(p - Vec3{0, 0, e})) / (2 * e)};
>       ++total;
>       // Where the nearest point jumps (a crease of the field) the differences mean nothing: there
>       // their length falls short of 1.
>       if (std::fabs(fg::norm(fd) - 1.0) > 1e-7) {
>         continue;
>       }
>       ++smooth;
>       ASSERT_LE(fg::norm(g - fd), 1e-6) << label(c);
>     }
>     EXPECT_GT(smooth * 10, total * 9) << label(c);
>   }
> }
>
> TEST(Prim, GradientOnTheSurfaceIsTheFaceNormal) {
>   const Params box{1, 2, 3};
>   EXPECT_EQ(fg::prim::eval(Shape::Box, box, IVec3(Vec3{1, 0.5, 0.5})).gradient, (Vec3{1, 0, 0}));
>   EXPECT_EQ(fg::prim::eval(Shape::Box, box, IVec3(Vec3{0.5, -2, 0.5})).gradient, (Vec3{0, -1, 0}));
>   const Params cyl{3, 4};
>   EXPECT_EQ(fg::prim::eval(Shape::Cylinder, cyl, IVec3(Vec3{1, 1, 4})).gradient, (Vec3{0, 0, 1}));
>   const Vec3 g = fg::prim::eval(Shape::Cylinder, cyl, IVec3(Vec3{3, 0, 1})).gradient;
>   EXPECT_NEAR(fg::norm(g - Vec3{1, 0, 0}), 0.0, 1e-15);
> }
>
> TEST(Prim, FaceNumbers) {
>   const auto face = [](Shape s, const Params& k, Vec3 p) {
>     return fg::prim::eval(s, k, IVec3(p)).face;
>   };
>   const Params box{1, 2, 3};
>   EXPECT_EQ(face(Shape::Box, box, {-9, 0, 0}), 0U);
>   EXPECT_EQ(face(Shape::Box, box, {9, 0, 0}), 1U);
>   EXPECT_EQ(face(Shape::Box, box, {0, -9, 0}), 2U);
>   EXPECT_EQ(face(Shape::Box, box, {0, 9, 0}), 3U);
>   EXPECT_EQ(face(Shape::Box, box, {0, 0, -9}), 4U);
>   EXPECT_EQ(face(Shape::Box, box, {0, 0, 9}), 5U);
>   EXPECT_EQ(face(Shape::Box, box, {0.9, 0, 0}), 1U);     // inside, nearest wall
>   EXPECT_EQ(face(Shape::Box, box, {0, 0.5, -2.9}), 4U);  // inside, nearest wall
>   EXPECT_EQ(face(Shape::Box, box, {0, 0, 0}), 0U);       // a tie: the lower number
>   EXPECT_EQ(face(Shape::Box, box, {5, 5, 0}), 1U);       // an edge between 1 and 3: the lower
>   EXPECT_EQ(std::string(fg::prim::face_name(Shape::Box, 4)), "z-");
>
>   const Params cyl{3, 4};
>   EXPECT_EQ(face(Shape::Cylinder, cyl, {9, 0, 0}), 0U);
>   EXPECT_EQ(face(Shape::Cylinder, cyl, {1, 0, -9}), 1U);
>   EXPECT_EQ(face(Shape::Cylinder, cyl, {1, 0, 9}), 2U);
>   EXPECT_EQ(face(Shape::Cylinder, cyl, {2.9, 0, 0}), 0U);
>   EXPECT_EQ(face(Shape::Cylinder, cyl, {0, 0, 3.9}), 2U);
>   EXPECT_EQ(face(Shape::Cylinder, cyl, {5, 0, 6}), 0U);  // the rim: side and top tie
>   EXPECT_EQ(std::string(fg::prim::face_name(Shape::Cylinder, 1)), "bottom");
>
>   const Params cap{1, 2};
>   EXPECT_EQ(face(Shape::Capsule, cap, {5, 0, 1}), 0U);
>   EXPECT_EQ(face(Shape::Capsule, cap, {0.2, 0, -5}), 1U);
>   EXPECT_EQ(face(Shape::Capsule, cap, {0.2, 0, 5}), 2U);
>
>   const Params cone{3, 1, 2};
>   EXPECT_EQ(face(Shape::Cone, cone, {9, 0, 0}), 0U);
>   EXPECT_EQ(face(Shape::Cone, cone, {0.5, 0, -9}), 1U);
>   EXPECT_EQ(face(Shape::Cone, cone, {0.5, 0, 9}), 2U);
>
>   EXPECT_EQ(face(Shape::Sphere, {2}, {1, 1, 1}), 0U);
>   EXPECT_EQ(face(Shape::Torus, {5, 1}, {1, 1, 1}), 0U);
>   EXPECT_EQ(face(Shape::Plane, {0, 0, 1, 0}, {1, 1, 1}), 0U);
>   EXPECT_EQ(fg::prim::face_count(Shape::Box), 6);
>   EXPECT_EQ(fg::prim::face_count(Shape::Cone), 3);
>   EXPECT_EQ(fg::prim::face_count(Shape::Torus), 1);
> }
>
> TEST(Prim, RangeContainsEveryValueAndNarrowsWithTheBox) {
>   std::mt19937_64 rng(kSeed + 6);
>   for (const Case& c : cases()) {
>     for (const double reach : {2.0, 0.1, 1e-3}) {
>       for (int i = 0; i < 300; ++i) {
>         const Vec3 centre = random_point(rng, 1.5 * c.size);
>         const Vec3 half{between(rng, 0, reach), between(rng, 0, reach), between(rng, 0, reach)};
>         const IVec3 box(Box3{centre - half, centre + half});
>         const Interval r = fg::prim::range(c.shape, c.k, box);
>         ASSERT_TRUE(r.is_valid()) << label(c);
>         for (int j = 0; j < 12; ++j) {
>           const Vec3 p{between(rng, box.x.lo(), box.x.hi()), between(rng, box.y.lo(), box.y.hi()),
>                        between(rng, box.z.lo(), box.z.hi())};
>           ASSERT_TRUE(r.contains(at(c, p).value)) << label(c);
>         }
>         ASSERT_TRUE(r.contains(at(c, centre).value)) << label(c);
>         // The distance changes by at most 1 per mm, so the true range is no wider than the box's
>         // diagonal. The interval formula may overshoot that by a fixed factor, not more.
>         ASSERT_LE(width(r), 8.0 * 2.0 * fg::norm(half) + 1e-12) << label(c);
>       }
>     }
>   }
> }
>
> TEST(Prim, SpecialPositionsGiveAValidAndRepeatableAnswer) {
>   struct Special {
>     Shape shape;
>     Params k;
>     Vec3 p;
>     double value;
>   };
>   const Special specials[] = {
>       {Shape::Sphere, {2}, {0, 0, 0}, -2},                     // the centre
>       {Shape::Cylinder, {3, 4}, {0, 0, 1}, -3},                // on the axis
>       {Shape::Cylinder, {3, 9}, {0, 0, 0}, -3},                // the middle
>       {Shape::Capsule, {1, 2}, {0, 0, 0.5}, -1},               // on the segment
>       {Shape::Capsule, {1, 2}, {0, 0, 2}, -1},                 // the end of the segment
>       {Shape::Cone, {3, 0, 2}, {0, 0, 2}, 0},                  // the tip
>       {Shape::Cone, {3, 0, 2}, {0, 0, 0}, -1.2},               // on the axis
>       {Shape::Torus, {5, 2}, {5, 0, 0}, -2},                   // on the centre circle
>       {Shape::Torus, {5, 2}, {0, 0, 0}, 3},                    // on the axis
>       {Shape::Torus, {5, 2}, {0, 0, 4}, std::sqrt(41.0) - 2},  // on the axis, above the plane
>       {Shape::Box, {1, 1, 1}, {0, 0, 0}, -1},                  // the centre
>       {Shape::Box, {1, 2, 3}, {1, 2, 3}, 0},                   // a corner
>       {Shape::Plane, {0, 0, 2, 4}, {7, 7, 2}, 0},              // on the plane
>   };
>   for (const Special& s : specials) {
>     const Sample a = fg::prim::eval(s.shape, s.k, IVec3(s.p));
>     const Sample b = fg::prim::eval(s.shape, s.k, IVec3(s.p));
>     const std::string what(fg::prim::name(s.shape));
>     EXPECT_NEAR(a.value.mid(), s.value, 1e-14) << what;
>     EXPECT_LE(width(a.value), 1e-13) << what;
>     EXPECT_TRUE(fg::prim::range(s.shape, s.k, a.closest).contains(0.0)) << what;
>     EXPECT_NEAR(fg::norm(s.p - a.closest.mid()), std::fabs(s.value), 1e-13) << what;
>     EXPECT_NEAR(fg::norm(a.gradient), 1.0, 1e-9) << what;
>     EXPECT_EQ(a.value, b.value) << what;
>     EXPECT_EQ(a.closest.mid(), b.closest.mid()) << what;
>     EXPECT_EQ(a.gradient, b.gradient) << what;
>     EXPECT_EQ(a.face, b.face) << what;
>   }
> }
>
> TEST(Prim, PlainDoubleKernelsAgreeWithTheIntervalOnes) {
>   std::mt19937_64 rng(kSeed + 7);
>   for (const Case& c : cases()) {
>     const Params& k = c.k;
>     for (const Vec3& p : query_points(c, rng, 2000)) {
>       double v = 0.0;
>       switch (c.shape) {
>         case Shape::Plane:
>           v = fg::prim::plane_value<double>(k[0], k[1], k[2], k[3], p.x, p.y, p.z);
>           break;
>         case Shape::Sphere:
>           v = fg::prim::sphere_value<double>(k[0], p.x, p.y, p.z);
>           break;
>         case Shape::Box:
>           v = fg::prim::box_value<double>(k[0], k[1], k[2], p.x, p.y, p.z);
>           break;
>         case Shape::Cylinder:
>           v = fg::prim::cylinder_value<double>(k[0], k[1], p.x, p.y, p.z);
>           break;
>         case Shape::Capsule:
>           v = fg::prim::capsule_value<double>(k[0], k[1], p.x, p.y, p.z);
>           break;
>         case Shape::Cone:
>           v = fg::prim::cone_value<double>(k[0], k[1], k[2], p.x, p.y, p.z);
>           break;
>         case Shape::Torus:
>           v = fg::prim::torus_value<double>(k[0], k[1], p.x, p.y, p.z);
>           break;
>       }
>       // The plain value is the same formula without the outward rounding, so it lies in the
>       // interval or within a few rounding steps of it.
>       const Interval i = at(c, p).value;
>       ASSERT_NEAR(v, i.mid(), i.rad() + 1e-13) << label(c);
>     }
>   }
> }
>
> TEST(Prim, SizesAreChecked) {
>   using fg::prim::check;
>   for (const Case& c : cases()) {
>     EXPECT_EQ(check(c.shape, c.k), "") << label(c);
>   }
>   const double nan = std::numeric_limits<double>::quiet_NaN();
>   const double inf = std::numeric_limits<double>::infinity();
>   EXPECT_NE(check(Shape::Sphere, {0}), "");
>   EXPECT_NE(check(Shape::Sphere, {-1}), "");
>   EXPECT_NE(check(Shape::Sphere, {nan}), "");
>   EXPECT_NE(check(Shape::Sphere, {inf}), "");
>   EXPECT_NE(check(Shape::Box, {1, 0, 1}), "");
>   EXPECT_NE(check(Shape::Cylinder, {1, -2}), "");
>   EXPECT_EQ(check(Shape::Capsule, {1, 0}), "");
>   EXPECT_NE(check(Shape::Capsule, {0, 1}), "");
>   EXPECT_NE(check(Shape::Cone, {0, 0, 1}), "");
>   EXPECT_NE(check(Shape::Cone, {1, -1, 1}), "");
>   EXPECT_NE(check(Shape::Cone, {1, 1, 0}), "");
>   EXPECT_NE(check(Shape::Torus, {1, 1}), "");
>   EXPECT_NE(check(Shape::Torus, {1, 2}), "");
>   EXPECT_NE(check(Shape::Plane, {0, 0, 0, 1}), "");
>   EXPECT_NE(check(Shape::Plane, {0, 0, 1, nan}), "");
>   // A message names the shape, the size and the value that was given.
>   EXPECT_EQ(check(Shape::Sphere, {-1}), "sphere: the radius must be greater than 0, but it is -1");
>   EXPECT_EQ(check(Shape::Torus, {1, 2}),
>             "torus: the tube radius must be smaller than the ring radius, but they are 2 and 1");
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Hand]] - `contains` [EXTRACTED]
- [[TEST()_8]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[kernels.h]] - `imports` [EXTRACTED]
- [[prim_support.h]] - `imports` [EXTRACTED]
- [[primitive.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[string_64]] - `imports` [EXTRACTED]
- [[vector_66]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Face_Loops