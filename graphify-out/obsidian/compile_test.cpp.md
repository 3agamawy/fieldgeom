---
source_file: "tests/compile_test.cpp"
type: "code"
community: "Expected Face Loops"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Face_Loops
---

# compile_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/compile_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/compile_test.cpp) · 267 lines

Recent commits:

- 2026-12-05 · `f6b0b014` · compile: the graph becomes leaves and a tape

Opening comment:

```cpp
// Tests for compile: the shape of the program, sizes and frames that are refused, and leaves
// that carry every transform above them (values, closest points, ranges and bounds in world
// coordinates, checked against a plain evaluation of the graph).
```

> [!abstract]- Full source (267 lines)
> ```cpp
> // Tests for compile: the shape of the program, sizes and frames that are refused, and leaves
> // that carry every transform above them (values, closest points, ranges and bounds in world
> // coordinates, checked against a plain evaluation of the graph).
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <random>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "scene_support.h"
>
> namespace {
>
> using fg::Box3;
> using fg::DistanceKind;
> using fg::Frame3;
> using fg::Interval;
> using fg::IVec3;
> using fg::Vec3;
> using fg::compile::compile;
> using fg::compile::Compiled;
> using fg::compile::LeafKind;
> using fg::compile::LeafSample;
> using fg::compile::Op;
> using fg::compile::Program;
> using fg::graph::Graph;
> using fg::graph::Kind;
> using fg::graph::Node;
> using fg::graph::NodeId;
> using fg::graph::ParamId;
> using fg::graph::Scalar;
> using namespace fg::test;
>
> constexpr std::uint64_t kSeed = 0x5eed'2a03;
>
> std::vector<Op> ops(const Program& p) {
>   std::vector<Op> out;
>   for (const fg::compile::Instr& i : p.tape) {
>     out.push_back(i.op);
>   }
>   return out;
> }
>
> std::vector<std::string> codes(const Compiled& c) {
>   std::vector<std::string> out;
>   for (const fg::Diagnostic& d : c.diagnostics) {
>     out.push_back(d.code);
>   }
>   return out;
> }
>
> TEST(Compile, TheBlockWithAHoleBecomesTwoLeavesAndAShortTape) {
>   Graph g;
>   const ParamId d = g.add_param("diameter", 10.0);
>   const NodeId block = g.add(Kind::Box, {}, {40.0, 30.0, 12.0}, "block");
>   const NodeId hole = g.add(Kind::Cylinder, {}, {Scalar(d), Scalar(20.0)}, "hole");
>   const NodeId part = g.add(Kind::Difference, {block, hole}, {});
>
>   const Compiled c = compile(g, part);
>   ASSERT_NE(c.program, nullptr);
>   EXPECT_TRUE(c.diagnostics.empty());
>   const Program& p = *c.program;
>   EXPECT_EQ(ops(p), (std::vector<Op>{Op::Leaf, Op::Leaf, Op::Neg, Op::Max}));
>   ASSERT_EQ(p.leaves.size(), 2U);
>   EXPECT_EQ(p.leaves[0].kind, LeafKind::Box);
>   EXPECT_EQ(p.leaves[0].params, (fg::prim::Params{20.0, 15.0, 6.0}));  // half sizes
>   EXPECT_EQ(p.leaves[0].source, block);
>   EXPECT_EQ(p.leaves[1].kind, LeafKind::Cylinder);
>   EXPECT_EQ(p.leaves[1].params, (fg::prim::Params{5.0, 10.0}));  // radius, half height
>   EXPECT_EQ(p.leaves[1].source, hole);
>   EXPECT_TRUE(p.leaves[0].place.identity);
>   EXPECT_EQ(p.leaves[0].instance, 0U);
>   ASSERT_EQ(p.instances.size(), 1U);
>   EXPECT_TRUE(p.instances[0].path.empty());
>   EXPECT_EQ(p.root_class.outside, DistanceKind::LowerBound);
>   EXPECT_EQ(p.root_class.inside, DistanceKind::Exact);
>   EXPECT_EQ(p.bounds, (Box3{{-20, -15, -6}, {20, 15, 6}})) << "the hole takes nothing outside";
>
>   // The parameter is read when compiling: a wider hole is a new program, the old one is as it was.
>   const Compiled wider = compile(g.with_param(d, 20.0), part);
>   ASSERT_NE(wider.program, nullptr);
>   EXPECT_EQ(wider.program->leaves[1].params, (fg::prim::Params{10.0, 10.0}));
>   EXPECT_EQ(p.leaves[1].params, (fg::prim::Params{5.0, 10.0}));
> }
>
> TEST(Compile, RefusesSizesThatDescribeNoShapeInTheGraphsOwnWords) {
>   const auto refused = [](Kind kind, std::initializer_list<Scalar> args, const std::string& word) {
>     Graph g;
>     const NodeId id = g.add(kind, {}, args, "part");
>     const Compiled c = compile(g, id);
>     EXPECT_EQ(c.program, nullptr);
>     ASSERT_EQ(c.diagnostics.size(), 1U);
>     EXPECT_EQ(c.diagnostics[0].code, "compile.size");
>     EXPECT_EQ(c.diagnostics[0].entity_id, id.v);
>     EXPECT_NE(c.diagnostics[0].message.find(word), std::string::npos) << c.diagnostics[0].message;
>     EXPECT_NE(c.diagnostics[0].message.find("\"part\""), std::string::npos);
>   };
>   refused(Kind::Sphere, {-2.0}, "diameter must be greater than 0, but it is -2");
>   refused(Kind::Box, {1.0, 0.0, 1.0}, "size along y");
>   refused(Kind::Cylinder, {1.0, -1.0}, "height");
>   refused(Kind::Capsule, {0.0, 1.0}, "diameter");
>   refused(Kind::Cone, {0.0, 0.0, 1.0}, "must not both be 0");
>   refused(Kind::Cone, {1.0, -1.0, 1.0}, "diameter at the z+ end must be 0 or more");
>   refused(Kind::Torus, {1.0, 2.0}, "tube diameter must be smaller than the ring diameter");
>   refused(Kind::Plane, {0.0, 0.0, 0.0, 1.0}, "normal must not be the zero vector");
>
>   // What validate finds comes through, and nothing is compiled.
>   Graph g;
>   const NodeId bad = g.add(Kind::Box, {}, {1.0, 2.0});
>   const Compiled c = compile(g, bad);
>   EXPECT_EQ(c.program, nullptr);
>   EXPECT_EQ(codes(c), (std::vector<std::string>{"graph.args"}));
> }
>
> TEST(Compile, RefusesAFrameThatIsNotRigid) {
>   Graph g;
>   const NodeId s = g.add(Kind::Sphere, {}, {2.0});
>   const NodeId skewed =
>       g.add(Kind::Transform, {s}, {0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.1, 1.0, 0.0, 0.0, 0.0, 1.0});
>   const Compiled c = compile(g, skewed);
>   EXPECT_EQ(c.program, nullptr);
>   EXPECT_EQ(codes(c), (std::vector<std::string>{"compile.frame"}));
>
>   const NodeId fine =
>       g.add(Kind::Transform, {s}, {1.0, 2.0, 3.0, 0.0, 1.0, 0.0, -1.0, 0.0, 0.0, 0.0, 0.0, 1.0});
>   EXPECT_NE(compile(g, fine).program, nullptr);
> }
>
> TEST(Compile, AMovedSphereAnswersInWorldCoordinates) {
>   Graph g;
>   const NodeId s = g.add(Kind::Sphere, {}, {2.0});
>   const NodeId moved = g.add(Kind::Transform, {s}, {5.0, 0.0, 0.0});
>   const Compiled c = compile(g, moved);
>   ASSERT_NE(c.program, nullptr);
>   const LeafSample a = fg::compile::leaf_eval(*c.program, 0, {8.0, 0.0, 0.0});
>   EXPECT_TRUE(a.value.contains(2.0));
>   EXPECT_LE(a.value.hi() - a.value.lo(), 1e-14);
>   EXPECT_NEAR(fg::norm(a.closest.mid() - Vec3{6, 0, 0}), 0.0, 1e-14);
>   EXPECT_NEAR(fg::norm(a.gradient - Vec3{1, 0, 0}), 0.0, 1e-14);
>   EXPECT_TRUE(a.lower_ok && a.upper_ok && a.has_closest);
>   EXPECT_FALSE(c.program->leaves[0].place.identity);
>   ASSERT_EQ(c.program->instances.size(), 2U);
>   EXPECT_EQ(c.program->instances[1].path, (std::vector<NodeId>{moved}));
>   EXPECT_EQ(c.program->leaves[0].instance, 1U);
> }
>
> TEST(Compile, LeavesUnderTheSameTransformsShareAnInstance) {
>   Graph g;
>   const NodeId a = g.add(Kind::Sphere, {}, {2.0});
>   const NodeId b = g.add(Kind::Box, {}, {1.0, 1.0, 1.0});
>   const NodeId pair = g.add(Kind::Union, {a, b}, {});
>   const NodeId left = g.add(Kind::Transform, {pair}, {-5.0, 0.0, 0.0});
>   const NodeId right = g.add(Kind::Transform, {pair}, {5.0, 0.0, 0.0});
>   const NodeId both = g.add(Kind::Union, {left, right}, {});
>   const Compiled c = compile(g, both);
>   ASSERT_NE(c.program, nullptr);
>   const Program& p = *c.program;
>   ASSERT_EQ(p.leaves.size(), 4U) << "one sub-shape used twice is two sets of leaves";
>   EXPECT_EQ(p.leaves[0].instance, p.leaves[1].instance);
>   EXPECT_EQ(p.leaves[2].instance, p.leaves[3].instance);
>   EXPECT_NE(p.leaves[0].instance, p.leaves[2].instance);
>   EXPECT_EQ(p.leaves[0].source, p.leaves[2].source) << "the same node, placed twice";
>   EXPECT_EQ(p.instances[p.leaves[2].instance].path, (std::vector<NodeId>{right}));
> }
>
> TEST(Compile, SuppressedInputsOfABooleanAreLeftOut) {
>   Graph g;
>   const NodeId block = g.add(Kind::Box, {}, {4.0, 4.0, 4.0});
>   const NodeId hole = g.add(Kind::Cylinder, {}, {1.0, 9.0});
>   const NodeId part = g.add(Kind::Difference, {block, hole}, {});
>   Node off = *g.find(hole);
>   off.suppressed = true;
>   const Compiled c = compile(g.with_node(off), part);
>   ASSERT_NE(c.program, nullptr);
>   EXPECT_EQ(ops(*c.program), (std::vector<Op>{Op::Leaf}));
>   EXPECT_EQ(c.program->root_class.outside, DistanceKind::Exact);
> }
>
> TEST(Compile, AScaleAboveAnOffsetScalesItsDistance) {
>   Graph g;
>   const NodeId s = g.add(Kind::Sphere, {}, {2.0});
>   const NodeId grown = g.add(Kind::Offset, {s}, {0.5});
>   const NodeId doubled = g.add(Kind::Scale, {grown}, {2.0});
>   const Compiled c = compile(g, doubled);
>   ASSERT_NE(c.program, nullptr);
>   ASSERT_EQ(ops(*c.program), (std::vector<Op>{Op::Leaf, Op::Offset}));
>   EXPECT_TRUE(c.program->tape[1].c.contains(1.0));
>   EXPECT_LE(c.program->tape[1].c.hi() - c.program->tape[1].c.lo(), 1e-15);
>   // Radius (1 + 0.5) * 2 = 3.
>   EXPECT_TRUE(IVec3(c.program->bounds).contains(Vec3{3, 0, 0}));
>   EXPECT_FALSE(IVec3(c.program->bounds).contains(Vec3{3.001, 0, 0}));
> }
>
> // One randomly placed and scaled part per scene, so that leaf 0 is the whole shape.
> TEST(Compile, PlacedLeavesAgreeWithThePlainEvaluationOfTheGraph) {
>   std::mt19937_64 rng(kSeed);
>   SceneOptions options;
>   options.planes = true;
>   for (int scene = 0; scene < 300; ++scene) {
>     Graph g;
>     const NodeId root = random_part(g, rng, options);
>     const Compiled c = compile(g, root);
>     ASSERT_NE(c.program, nullptr);
>     const Program& p = *c.program;
>     ASSERT_EQ(p.leaves.size(), 1U);
>     const IVec3 bounds = fg::inflate(IVec3(p.leaves[0].bounds), 1e-9);
>     for (int i = 0; i < 100; ++i) {
>       const Vec3 at = random_point(rng, 6.0);
>       const LeafSample s = fg::compile::leaf_eval(p, 0, at);
>       ASSERT_TRUE(s.value.is_valid());
>       ASSERT_LE(s.value.hi() - s.value.lo(), 1e-11);
>       ASSERT_NEAR(s.value.mid(), plain_field(g, root, at), 1e-11);
>       // The closest point: a box that holds a point of the surface, at the stated distance.
>       ASSERT_LE(fg::rad(s.closest), 1e-11);
>       ASSERT_TRUE(fg::compile::leaf_range(p, 0, s.closest).value.contains(0.0));
>       ASSERT_NEAR(fg::norm(at - s.closest.mid()), std::fabs(s.value.mid()), 1e-11);
>       ASSERT_NEAR(std::fabs(plain_field(g, root, s.closest.mid())), 0.0, 1e-11);
>       ASSERT_TRUE(bounds.contains(s.closest.mid()));
>       // The gradient: unit length, and the field grows along it at rate 1.
>       ASSERT_NEAR(fg::norm(s.gradient), 1.0, 1e-9);
>       const double h = 1e-6;
>       const double slope =
>           (plain_field(g, root, at + h * s.gradient) - plain_field(g, root, at - h * s.gradient)) /
>           (2 * h);
>       if (std::fabs(s.value.mid()) > 1e-3) {
>         ASSERT_GT(slope, 0.5) << "the gradient points the way the distance grows";
>       }
>     }
>   }
> }
>
> TEST(Compile, LeafRangesContainEveryValueAndNarrowWithTheBox) {
>   std::mt19937_64 rng(kSeed + 1);
>   SceneOptions options;
>   options.planes = true;
>   for (int scene = 0; scene < 200; ++scene) {
>     Graph g;
>     const NodeId root = random_part(g, rng, options);
>     const Compiled c = compile(g, root);
>     ASSERT_NE(c.program, nullptr);
>     for (const double reach : {1.0, 0.05, 1e-4}) {
>       for (int i = 0; i < 10; ++i) {
>         const Vec3 centre = random_point(rng, 6.0);
>         const Vec3 half{between(rng, 0, reach), between(rng, 0, reach), between(rng, 0, reach)};
>         const IVec3 box(Box3{centre - half, centre + half});
>         const Interval r = fg::compile::leaf_range(*c.program, 0, box).value;
>         ASSERT_TRUE(r.is_valid());
>         for (int j = 0; j < 8; ++j) {
>           const Vec3 at{between(rng, box.x.lo(), box.x.hi()), between(rng, box.y.lo(), box.y.hi()),
>                         between(rng, box.z.lo(), box.z.hi())};
>           // Both contain the true distance at that point, so they must overlap.
>           const Interval v = fg::compile::leaf_eval(*c.program, 0, at).value;
>           ASSERT_TRUE(r.lo() <= v.hi() && v.lo() <= r.hi());
>           ASSERT_TRUE(Interval(r.lo() - 1e-12, r.hi() + 1e-12).contains(v));
>         }
>         // However the leaf is turned, the range is no wider than the box allows: a distance
>         // changes by at most 1 per mm, here from the middle of the box to its far corner and back.
>         ASSERT_LE(r.hi() - r.lo(), 2.0 * fg::rad(box) + 1e-11);
>       }
>     }
>   }
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[TEST()_15]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[codes()]] - `contains` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[ops()]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[scene_support.h]] - `imports` [EXTRACTED]
- [[string_64]] - `imports` [EXTRACTED]
- [[vector_66]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Face_Loops