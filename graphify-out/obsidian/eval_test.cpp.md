---
source_file: "tests/eval_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# eval_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/eval_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/eval_test.cpp) · 444 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-05 · `2a1153101` · eval: the reference evaluator (P2 criteria 3 to 6)

Opening comment:

```cpp
// Tests for the reference evaluator (P2 criteria 3 to 6): what a result promises is checked
// against a brute-force search over the surface of random Boolean scenes and against a plain
// float64 evaluation of the graph, neither of which shares code with compile or eval.
```

> [!abstract]- Full source (444 lines)
> ```cpp
> // Tests for the reference evaluator (P2 criteria 3 to 6): what a result promises is checked
> // against a brute-force search over the surface of random Boolean scenes and against a plain
> // float64 evaluation of the graph, neither of which shares code with compile or eval.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <iostream>
> #include <random>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "scene_support.h"
>
> namespace {
>
> using fg::Box3;
> using fg::DistanceKind;
> using fg::Interval;
> using fg::IVec3;
> using fg::Vec3;
> using fg::compile::compile;
> using fg::compile::Compiled;
> using fg::compile::Program;
> using fg::eval::Certify;
> using fg::eval::Detail;
> using fg::eval::EvalOptions;
> using fg::eval::evaluate;
> using fg::eval::Sample;
> using fg::eval::Status;
> using fg::graph::Graph;
> using fg::graph::Kind;
> using fg::graph::NodeId;
> using namespace fg::test;
>
> constexpr std::uint64_t kSeed = 0x5eed'2a04;
> constexpr double kInf = std::numeric_limits<double>::infinity();
>
> std::shared_ptr<const Program> build(const Graph& g, NodeId root) {
>   const Compiled c = compile(g, root);
>   EXPECT_NE(c.program, nullptr);
>   for (const fg::Diagnostic& d : c.diagnostics) {
>     ADD_FAILURE() << d.code << ": " << d.message;
>   }
>   return c.program;
> }
>
> // The block of P2 criterion 25: 40 x 30 x 12 with a 10 mm hole through it along z.
> struct Block {
>   Graph g;
>   NodeId block;
>   NodeId hole;
>   NodeId part;
> };
> Block block_with_hole() {
>   Block b;
>   b.block = b.g.add(Kind::Box, {}, {40.0, 30.0, 12.0}, "block");
>   b.hole = b.g.add(Kind::Cylinder, {}, {10.0, 20.0}, "hole");
>   b.part = b.g.add(Kind::Difference, {b.block, b.hole}, {});
>   return b;
> }
>
> TEST(Eval, TheTapeAgreesWithAPlainEvaluationOfTheGraph) {
>   std::mt19937_64 rng(kSeed);
>   SceneOptions options;
>   options.planes = options.complements = options.offsets = true;
>   for (int i = 0; i < 200; ++i) {
>     const Scene scene = random_scene(rng, options);
>     const auto program = build(scene.graph, scene.root);
>     ASSERT_NE(program, nullptr);
>     for (int j = 0; j < 100; ++j) {
>       const Vec3 p = random_point(rng, 6.0);
>       const Detail d = evaluate(*program, p);
>       ASSERT_LE(d.field.hi() - d.field.lo(), 1e-10);
>       ASSERT_NEAR(d.field.mid(), plain_field(scene.graph, scene.root, p), 1e-10) << "scene " << i;
>       ASSERT_TRUE(d.distance.is_valid());
>     }
>   }
> }
>
> // P2 criterion 3. A result may be vague, but it may not be wrong: the surface is never nearer
> // than a result says, a certified distance is the distance, and the sign is the sign.
> TEST(Eval, WhatAResultPromisesHoldsOnRandomBooleanScenes) {
>   std::mt19937_64 rng(kSeed + 1);
>   SceneOptions options;
>   options.complements = true;
>   int certified = 0;
>   int bound_only = 0;
>   int witnessed = 0;
>   int total = 0;
>   for (int i = 0; i < 100; ++i) {
>     const Scene scene = random_scene(rng, options);
>     const auto program = build(scene.graph, scene.root);
>     ASSERT_NE(program, nullptr);
>     const SurfaceCloud cloud = surface_cloud(scene.graph, scene.root, 36);
>     for (int j = 0; j < 200; ++j) {
>       Vec3 p = random_point(rng, 5.0);
>       if (j % 4 == 0 && !cloud.points.empty()) {
>         // Close to the surface, on either side.
>         p = cloud.points[rng() % cloud.points.size()] + random_point(rng, j % 8 == 0 ? 1e-5 : 0.05);
>       }
>       const Detail d = evaluate(*program, p);
>       const Sample& s = d.sample;
>       const double plain = plain_field(scene.graph, scene.root, p);
>       const double brute = nearest(cloud, p);  // a surface point is this near: |distance| <= brute
>       const std::string where = "scene " + std::to_string(i) + ", point " + std::to_string(j);
>       ++total;
>
>       ASSERT_NE(s.status, Status::Unknown) << where << ": exact parts never give 'unknown'";
>       ASSERT_GE(s.error_bound, 0.0) << where;
>       ASSERT_LE(std::fabs(s.value) - s.error_bound, brute + 1e-9)
>           << where << ": the surface is nearer than the result says";
>       if (std::fabs(s.value) > s.error_bound && std::fabs(plain) > 1e-9) {
>         ASSERT_EQ(s.value < 0.0, plain < 0.0) << where << ": wrong side";
>       }
>       ASSERT_TRUE(d.distance.contains(s.value) || s.status != Status::Certified) << where;
>       if (s.status == Status::Certified) {
>         ++certified;
>         ASSERT_LE(s.error_bound, 1e-9) << where;
>         ASSERT_GE(std::fabs(s.value) + s.error_bound, brute - cloud.cover - 1e-9)
>             << where << ": certified, but no surface is that near";
>       } else {
>         ++bound_only;
>       }
>       if (d.has_closest) {
>         // The closest point is a point of the surface of the whole shape: the plain field is 0
>         // there and takes both signs right beside it. And it is as far away as the value says.
>         ++witnessed;
>         const Vec3 q = d.closest.mid();
>         ASSERT_LE(fg::rad(d.closest), 1e-9) << where;
>         ASSERT_NEAR(plain_field(scene.graph, scene.root, q), 0.0, 1e-9) << where;
>         ASSERT_TRUE(changes_sign_near(scene.graph, scene.root, q, 1e-5))
>             << where << ": the closest point is not on the surface. p = (" << p.x << ", " << p.y
>             << ", " << p.z << "), value " << s.value << ", q = (" << q.x << ", " << q.y << ", "
>             << q.z << "), leaf of "
>             << fg::graph::kind_name(scene.graph.find(NodeId{s.patch.node()})->kind) << " face "
>             << s.patch.face();
>         ASSERT_EQ(s.status, Status::Certified) << where;
>         ASSERT_NEAR(fg::norm(p - q), std::fabs(s.value), 1e-9) << where;
>       }
>     }
>   }
>   // The test must have seen all of it.
>   EXPECT_GT(certified, total / 2);
>   EXPECT_GT(bound_only, total / 50);
>   EXPECT_GT(witnessed, total / 2);
>   std::cout << "[   info   ] " << total << " points: " << certified << " certified, " << bound_only
>             << " bound-only, " << witnessed << " with a closest point on the surface\n";
> }
>
> // P2 criterion 4. A side that the graph declares exact is exact with no help from the witness
> // check, and a side declared a lower bound is at least that.
> TEST(Eval, DeclaredClassesAreTrue) {
>   std::mt19937_64 rng(kSeed + 2);
>   SceneOptions options;
>   options.planes = options.complements = options.offsets = true;
>   EvalOptions plain_rules;
>   plain_rules.certify = Certify::None;
>   int exact_sides = 0;
>   int bound_sides = 0;
>   for (int i = 0; i < 200; ++i) {
>     const Scene scene = random_scene(rng, options);
>     const auto program = build(scene.graph, scene.root);
>     ASSERT_NE(program, nullptr);
>     EXPECT_EQ(program->root_class, scene.graph.classify(scene.root));
>     for (int j = 0; j < 100; ++j) {
>       const Vec3 p = random_point(rng, 6.0);
>       const double plain = plain_field(scene.graph, scene.root, p);
>       if (std::fabs(plain) < 1e-6) {
>         continue;
>       }
>       const DistanceKind declared =
>           plain > 0.0 ? program->root_class.outside : program->root_class.inside;
>       const Sample s = evaluate(*program, p, plain_rules).sample;
>       if (declared == DistanceKind::Exact) {
>         ++exact_sides;
>         ASSERT_EQ(s.status, Status::Certified) << "scene " << i;
>         ASSERT_NEAR(s.value, plain, 1e-10) << "scene " << i;
>         ASSERT_LE(s.error_bound, 1e-10);
>       } else {
>         ++bound_sides;
>         ASSERT_EQ(declared, DistanceKind::LowerBound);
>         ASSERT_NE(s.status, Status::Unknown) << "scene " << i;
>         ASSERT_NEAR(s.value, plain, 1e-10) << "scene " << i;
>       }
>     }
>   }
>   EXPECT_GT(exact_sides, 1000);
>   EXPECT_GT(bound_sides, 1000);
> }
>
> // The known case where min/max is not the distance: outside the corner of an intersection.
> TEST(Eval, ACreaseIsNotClaimedExact) {
>   Graph g;
>   const NodeId left = g.add(Kind::Plane, {}, {1.0, 0.0, 0.0, 0.0});   // x <= 0
>   const NodeId below = g.add(Kind::Plane, {}, {0.0, 1.0, 0.0, 0.0});  // y <= 0
>   const NodeId corner = g.add(Kind::Intersection, {left, below}, {});
>   const auto program = build(g, corner);
>   ASSERT_NE(program, nullptr);
>   EXPECT_EQ(program->root_class.outside, DistanceKind::LowerBound);
>   EXPECT_EQ(program->root_class.inside, DistanceKind::Exact);
>
>   // At (1, 1) both planes are 1 away, the corner itself is sqrt(2) away.
>   const Detail out = evaluate(*program, {1.0, 1.0, 0.0});
>   EXPECT_EQ(out.sample.status, Status::BoundOnly);
>   EXPECT_NEAR(out.sample.value, 1.0, 1e-15);
>   EXPECT_FALSE(out.has_closest);
>   EXPECT_EQ(out.distance.hi(), kInf) << "no upper bound is claimed";
>   EXPECT_LE(out.distance.lo(), std::sqrt(2.0));
>
>   // Off the diagonal the nearest point is on one plane, and the witness check sees that.
>   const Detail side = evaluate(*program, {1.0, -3.0, 0.0});
>   EXPECT_EQ(side.sample.status, Status::Certified);
>   EXPECT_NEAR(side.sample.value, 1.0, 1e-15);
>   // Inside, the larger of the two (the nearer wall) is the distance.
>   const Detail in = evaluate(*program, {-2.0, -5.0, 0.0});
>   EXPECT_EQ(in.sample.status, Status::Certified);
>   EXPECT_NEAR(in.sample.value, -2.0, 1e-15);
> }
>
> // P2 criterion 5, by hand.
> TEST(Eval, TheBlockWithAHole) {
>   const Block b = block_with_hole();
>   const auto program = build(b.g, b.part);
>   ASSERT_NE(program, nullptr);
>
>   // On the axis of the hole: outside the part, 5 from the wall.
>   const Sample axis = evaluate(*program, {0, 0, 0}).sample;
>   EXPECT_EQ(axis.status, Status::Certified);
>   EXPECT_NEAR(axis.value, 5.0, 1e-14);
>   EXPECT_LE(axis.error_bound, 1e-14);
>   EXPECT_EQ(axis.patch.node(), b.hole.v);
>   EXPECT_EQ(axis.patch.face(), 0U);  // the side of the cylinder: the wall of the hole
>
>   // On the wall.
>   const Sample wall = evaluate(*program, {0, 5, 2}).sample;
>   EXPECT_EQ(wall.status, Status::Certified);
>   EXPECT_NEAR(wall.value, 0.0, 1e-14);
>   EXPECT_LE(wall.error_bound, 1e-14);
>   EXPECT_EQ(wall.patch.node(), b.hole.v);
>   // The field of the part grows towards the axis there: out of the material.
>   EXPECT_NEAR(fg::norm(wall.gradient - Vec3{0, -1, 0}), 0.0, 1e-12);
>
>   // In the material, 5 from the wall and 6 from the top: the wall is nearer.
>   const Sample in = evaluate(*program, {10, 0, 0}).sample;
>   EXPECT_EQ(in.status, Status::Certified);
>   EXPECT_NEAR(in.value, -5.0, 1e-14);
>   EXPECT_EQ(in.patch.node(), b.hole.v);
>   // In the material near the top.
>   const Sample top = evaluate(*program, {15, 0, 5}).sample;
>   EXPECT_EQ(top.status, Status::Certified);
>   EXPECT_NEAR(top.value, -1.0, 1e-14);
>   EXPECT_EQ(top.patch.node(), b.block.v);
>   EXPECT_EQ(top.patch.face(), 5U);  // z+
>
>   // Outside, beside the block.
>   const Sample out = evaluate(*program, {30, 0, 0}).sample;
>   EXPECT_EQ(out.status, Status::Certified);
>   EXPECT_NEAR(out.value, 10.0, 1e-14);
>   EXPECT_EQ(out.patch.node(), b.block.v);
>   EXPECT_EQ(out.patch.face(), 1U);  // x+
>
>   // Above the mouth of the hole: the top face is 4 below, but it has a hole in it there. The
>   // nearest material is the rim, sqrt(4^2 + 4^2) away. Only the bound is reported.
>   const Detail mouth = evaluate(*program, {1, 0, 10});
>   EXPECT_EQ(mouth.sample.status, Status::BoundOnly);
>   EXPECT_NEAR(mouth.sample.value, 4.0, 1e-14);
>   EXPECT_FALSE(mouth.has_closest);
> }
>
> TEST(Eval, UnionOfTwoSpheres) {
>   Graph g;
>   const NodeId ball = g.add(Kind::Sphere, {}, {2.0});
>   const NodeId a = g.add(Kind::Transform, {ball}, {-0.5, 0.0, 0.0});
>   const NodeId b = g.add(Kind::Transform, {ball}, {0.5, 0.0, 0.0});
>   const NodeId both = g.add(Kind::Union, {a, b}, {});
>   const auto program = build(g, both);
>   ASSERT_NE(program, nullptr);
>
>   // Outside, the smaller distance is the distance. No witness is needed.
>   EvalOptions plain_rules;
>   plain_rules.certify = Certify::None;
>   const Sample out = evaluate(*program, {3, 0, 0}, plain_rules).sample;
>   EXPECT_EQ(out.status, Status::Certified);
>   EXPECT_NEAR(out.value, 1.5, 1e-14);
>   EXPECT_EQ(out.patch.instance(), 2U) << "the second placement of the same sphere";
>
>   // In the middle of the overlap, min gives 0.5, the depth inside either ball. The real surface
>   // of the union is the circle where the balls cross, sqrt(0.75) away. The nearest point of ball
>   // a is inside ball b, so the witness check fails and only the bound is reported.
>   const Detail mid = evaluate(*program, {0, 0, 0});
>   EXPECT_EQ(mid.sample.status, Status::BoundOnly);
>   EXPECT_NEAR(mid.sample.value, -0.5, 1e-14);
>   EXPECT_EQ(mid.distance.lo(), -kInf);
>   EXPECT_FALSE(mid.has_closest);
>
>   // Inside ball a only, near its far side: its nearest point is on the union's surface.
>   const Detail far = evaluate(*program, {-1.2, 0, 0});
>   EXPECT_EQ(far.sample.status, Status::Certified);
>   EXPECT_NEAR(far.sample.value, -0.3, 1e-14);
>   EXPECT_TRUE(far.has_closest);
>   EXPECT_NEAR(fg::norm(far.closest.mid() - Vec3{-1.5, 0, 0}), 0.0, 1e-14);
>   // Without the witness check that same point is a bound only.
>   EXPECT_EQ(evaluate(*program, {-1.2, 0, 0}, plain_rules).sample.status, Status::BoundOnly);
> }
>
> TEST(Eval, OffsetsScaleAndComplement) {
>   Graph g;
>   const NodeId cube = g.add(Kind::Box, {}, {2.0, 2.0, 2.0});
>   const NodeId rounded = g.add(Kind::Offset, {cube}, {0.5});
>   const auto grown = build(g, rounded);
>   ASSERT_NE(grown, nullptr);
>   // Beyond the grown surface the value is exact: the distance to the cube, less 0.5.
>   const Sample out = evaluate(*grown, {3, 3, 0}).sample;
>   EXPECT_EQ(out.status, Status::Certified);
>   EXPECT_NEAR(out.value, std::sqrt(8.0) - 0.5, 1e-14);
>   // Inside it is a bound.
>   const Sample in = evaluate(*grown, {0, 0, 0}).sample;
>   EXPECT_EQ(in.status, Status::BoundOnly);
>   EXPECT_NEAR(in.value, -1.5, 1e-14);
>
>   // Shrinking a 4 mm cube by 0.5 gives a sharp 3 mm cube. Exact inside, a bound outside: at
>   // (3, 3, 0) the value is sqrt(2) + 0.5, the sharp edge is sqrt(4.5) away.
>   const NodeId big = g.add(Kind::Box, {}, {4.0, 4.0, 4.0});
>   const auto shrunk = build(g, g.add(Kind::Offset, {big}, {-0.5}));
>   ASSERT_NE(shrunk, nullptr);
>   const Sample deep = evaluate(*shrunk, {0, 0, 0}).sample;
>   EXPECT_EQ(deep.status, Status::Certified);
>   EXPECT_NEAR(deep.value, -1.5, 1e-14);
>   const Sample beside = evaluate(*shrunk, {3, 3, 0}).sample;
>   EXPECT_EQ(beside.status, Status::BoundOnly);
>   EXPECT_NEAR(beside.value, std::sqrt(2.0) + 0.5, 1e-14);
>   EXPECT_LT(beside.value, std::sqrt(4.5));
>
>   // A sphere of diameter 2 scaled by 3 has radius 3.
>   const NodeId ball = g.add(Kind::Sphere, {}, {2.0});
>   const auto scaled = build(g, g.add(Kind::Scale, {ball}, {3.0}));
>   ASSERT_NE(scaled, nullptr);
>   const Sample s = evaluate(*scaled, {5, 0, 0}).sample;
>   EXPECT_EQ(s.status, Status::Certified);
>   EXPECT_NEAR(s.value, 2.0, 1e-14);
>
>   // A complement swaps inside and outside and keeps the surface.
>   const auto hollow = build(g, g.add(Kind::Complement, {ball}, {}));
>   ASSERT_NE(hollow, nullptr);
>   const Sample centre = evaluate(*hollow, {0, 0, 0.25}).sample;
>   EXPECT_EQ(centre.status, Status::Certified);
>   EXPECT_NEAR(centre.value, 0.75, 1e-14);
>   EXPECT_NEAR(fg::norm(centre.gradient - Vec3{0, 0, -1}), 0.0, 1e-12);
> }
>
> // P2 criterion 6: parts that touch tie, and a tie is never certified.
> TEST(Eval, TouchingPartsReportABoundOnly) {
>   Graph g;
>   const NodeId cube = g.add(Kind::Box, {}, {2.0, 2.0, 2.0});
>   const NodeId a = g.add(Kind::Transform, {cube}, {1.0, 1.0, 1.0});  // x from 0 to 2
>   const NodeId b = g.add(Kind::Transform, {cube}, {3.0, 1.0, 1.0});  // x from 2 to 4
>   const auto program = build(g, g.add(Kind::Union, {a, b}, {}));
>   ASSERT_NE(program, nullptr);
>
>   // On the shared face, 1 mm inside the union.
>   const Detail on = evaluate(*program, {2, 1, 1});
>   EXPECT_EQ(on.sample.status, Status::BoundOnly);
>   EXPECT_LE(std::fabs(on.sample.value), on.sample.error_bound) << "no side is claimed";
>   EXPECT_LE(on.sample.error_bound, 1e-14);
>   EXPECT_FALSE(on.has_closest);
>   // Just beside it: the nearest face of a is the shared one, which is not surface of the union.
>   const Detail near = evaluate(*program, {1.9, 1, 1});
>   EXPECT_EQ(near.sample.status, Status::BoundOnly);
>   EXPECT_NEAR(near.sample.value, -0.1, 1e-14);
>   EXPECT_LT(near.sample.value, -near.sample.error_bound) << "inside is certain";
>   // Away from the shared face everything is certified again.
>   const Detail away = evaluate(*program, {0.3, 1, 1});
>   EXPECT_EQ(away.sample.status, Status::Certified);
>   EXPECT_NEAR(away.sample.value, -0.3, 1e-14);
>   // Which part wins a tie is fixed: the lower leaf.
>   EXPECT_EQ(on.sample.patch.instance(), 1U);
> }
>
> TEST(Eval, ABatchEqualsOnePointAtATimeForAnyNumberOfThreads) {
>   std::mt19937_64 rng(kSeed + 3);
>   SceneOptions options;
>   options.planes = options.complements = options.offsets = true;
>   for (int i = 0; i < 5; ++i) {
>     const Scene scene = random_scene(rng, options);
>     const auto program = build(scene.graph, scene.root);
>     ASSERT_NE(program, nullptr);
>     std::vector<Vec3> points;
>     for (int j = 0; j < 1003; ++j) {
>       points.push_back(random_point(rng, 6.0));
>     }
>     std::vector<Sample> single(points.size());
>     for (std::size_t j = 0; j < points.size(); ++j) {
>       single[j] = evaluate(*program, points[j]).sample;
>     }
>     for (const unsigned threads : {1U, 2U, 7U}) {
>       std::vector<Sample> batch(points.size());
>       fg::eval::make_reference_evaluator(program, threads)->eval(points, EvalOptions{}, batch);
>       EXPECT_EQ(batch, single) << threads << " thread(s)";
>     }
>     // And again, to the last bit.
>     std::vector<Sample> again(points.size());
>     fg::eval::make_reference_evaluator(program, 3)->eval(points, EvalOptions{}, again);
>     EXPECT_EQ(again, single);
>   }
> }
>
> TEST(Eval, RangesContainTheFieldOverABox) {
>   std::mt19937_64 rng(kSeed + 4);
>   SceneOptions options;
>   options.planes = options.complements = options.offsets = true;
>   for (int i = 0; i < 100; ++i) {
>     const Scene scene = random_scene(rng, options);
>     const auto program = build(scene.graph, scene.root);
>     ASSERT_NE(program, nullptr);
>     const auto evaluator = fg::eval::make_reference_evaluator(program);
>     for (const double reach : {1.0, 0.05, 1e-4}) {
>       std::vector<Box3> boxes;
>       for (int j = 0; j < 20; ++j) {
>         const Vec3 centre = random_point(rng, 6.0);
>         const Vec3 half{between(rng, 0, reach), between(rng, 0, reach), between(rng, 0, reach)};
>         boxes.push_back({centre - half, centre + half});
>       }
>       std::vector<fg::eval::Range> ranges(boxes.size());
>       evaluator->range(boxes, ranges);
>       for (std::size_t j = 0; j < boxes.size(); ++j) {
>         const Box3& box = boxes[j];
>         ASSERT_LE(ranges[j].lo, ranges[j].hi);
>         for (int k = 0; k < 8; ++k) {
>           const Vec3 p{between(rng, box.lo.x, box.hi.x), between(rng, box.lo.y, box.hi.y),
>                        between(rng, box.lo.z, box.hi.z)};
>           const double f = plain_field(scene.graph, scene.root, p);
>           ASSERT_GE(f, ranges[j].lo - 1e-10) << "scene " << i;
>           ASSERT_LE(f, ranges[j].hi + 1e-10) << "scene " << i;
>         }
>         ASSERT_LE(ranges[j].hi - ranges[j].lo, 2.0 * fg::rad(IVec3(box)) + 1e-10);
>       }
>     }
>   }
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Block]] - `contains` [EXTRACTED]
- [[TEST()_13]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[block_with_hole()_1]] - `contains` [EXTRACTED]
- [[build()_1]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[scene_support.h]] - `imports` [EXTRACTED]
- [[string_122]] - `imports` [EXTRACTED]
- [[vector_129]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225