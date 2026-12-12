---
source_file: "tests/solid_leaf_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# solid_leaf_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/solid_leaf_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp) · 519 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-06 · `54f041186` · eval: a witness completes a value only on a known side
- 2026-12-05 · `4b9f58050` · brep: a cone face that holds its apex with nothing there reaches the apex
- 2026-12-05 · `50a34c568` · compile: an imported solid is a leaf of a program

Opening comment:

```cpp
// Tests for an imported solid as a leaf of a field graph (docs/specs/P2.md, section 2.2): alone,
// placed and scaled, and inside Booleans with primitives. The reference is the Boolean twin of
// the model put through the same graph, which reaches the evaluator through the primitives only.
```

> [!abstract]- Full source (519 lines)
> ```cpp
> // Tests for an imported solid as a leaf of a field graph (docs/specs/P2.md, section 2.2): alone,
> // placed and scaled, and inside Booleans with primitives. The reference is the Boolean twin of
> // the model put through the same graph, which reaches the evaluator through the primitives only.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <functional>
> #include <iostream>
> #include <memory>
> #include <random>
> #include <string>
> #include <vector>
>
> #include "brep_support.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/eval/evaluator.h"
>
> namespace {
>
> using fg::Box3;
> using fg::Frame3;
> using fg::Interval;
> using fg::IVec3;
> using fg::Vec3;
> using fg::brep::FaceSet;
> using fg::brep::FaceSetSample;
> using fg::compile::Compiled;
> using fg::compile::Program;
> using fg::eval::Detail;
> using fg::eval::Status;
> using fg::graph::ResourceId;
> using namespace fg::test;
>
> constexpr std::uint64_t kSeed = 0x5eed'2c11;
>
> // One test model: the solid, its twin and points on its faces.
> struct Solid {
>   std::string file;
>   fg::io::ImportResult result;
>   const fg::brep::Model* model = nullptr;
>   std::shared_ptr<const FaceSet> set;
>   fg::Diagnostics diagnostics;
>   FaceCloud cloud;
> };
> std::unique_ptr<Solid> load(const std::string& file) {
>   auto s = std::make_unique<Solid>();
>   s->file = file;
>   s->result = import_step(file);
>   EXPECT_EQ(s->result.parts.size(), 1U) << file;
>   const fg::io::Part& part = s->result.parts.at(0);
>   s->model = &part.model;
>   s->set =
>       FaceSet::build(part.model, 0, part.check.solids.at(0).measured_tolerance, s->diagnostics);
>   s->cloud = face_cloud(part.model, 0, twin_of(file), 24);
>   return s;
> }
> fg::compile::Resources only(const std::shared_ptr<const FaceSet>& set) {
>   return [set](const ResourceId& id) {
>     return id.hash == set->info().id ? set : std::shared_ptr<const FaceSet>();
>   };
> }
>
> // The same graph twice: once around the imported solid and once around its twin.
> using Wrap = std::function<NodeId(Graph&, NodeId)>;
> struct Pair {
>   std::shared_ptr<const Program> solid;
>   std::shared_ptr<const Program> twin;
>   NodeId leaf;
> };
> Pair both(const Solid& s, const Wrap& wrap) {
>   Pair out;
>   Graph g;
>   out.leaf = g.add_face_set(ResourceId{s.set->info().id}, true, s.file);
>   const Compiled a = fg::compile::compile(g, wrap(g, out.leaf), only(s.set));
>   for (const fg::Diagnostic& d : a.diagnostics) {
>     ADD_FAILURE() << s.file << ": " << d.code << ": " << d.message;
>   }
>   out.solid = a.program;
>   Twin t = twin_of(s.file);
>   const Compiled b = fg::compile::compile(t.g, wrap(t.g, t.root));
>   EXPECT_TRUE(b.diagnostics.empty()) << s.file;
>   out.twin = b.program;
>   return out;
> }
>
> struct Tally {
>   int points = 0;
>   int certified = 0;
>   int twin_certified = 0;
>   int failures = 0;
>   double widest = 0.0;
> };
> // At every point the two programs describe the same solid: the signs agree wherever both are
> // sure, and two certified distances agree within their bounds.
> Tally compare(const Pair& pair, const std::vector<Vec3>& points, const std::string& label) {
>   Tally t;
>   for (const Vec3& p : points) {
>     const Detail a = fg::eval::evaluate(*pair.solid, p);
>     const Detail b = fg::eval::evaluate(*pair.twin, p);
>     ++t.points;
>     const auto fail = [&](const char* what) {
>       if (++t.failures <= 5) {
>         ADD_FAILURE() << label << ": " << what << " at (" << p.x << ", " << p.y << ", " << p.z
>                       << "): solid " << a.sample.value << " +- " << a.sample.error_bound << " ("
>                       << to_string(a.sample.status) << "), twin " << b.sample.value << " +- "
>                       << b.sample.error_bound << " (" << to_string(b.sample.status) << ")";
>       }
>     };
>     const bool sure_a = a.sample.status != Status::Unknown &&
>                         std::fabs(a.sample.value) > a.sample.error_bound + 1e-9;
>     const bool sure_b = b.sample.status != Status::Unknown &&
>                         std::fabs(b.sample.value) > b.sample.error_bound + 1e-9;
>     if (sure_a && sure_b && (a.sample.value > 0.0) != (b.sample.value > 0.0)) {
>       fail("the signs differ");
>     }
>     if (a.sample.status == Status::Certified) {
>       ++t.certified;
>       t.widest = std::max(t.widest, a.sample.error_bound);
>       if (!std::isfinite(a.sample.error_bound)) {
>         fail("certified without a bound");
>       }
>     }
>     if (b.sample.status == Status::Certified) {
>       ++t.twin_certified;
>     }
>     if (a.sample.status == Status::Certified && b.sample.status == Status::Certified &&
>         std::fabs(a.sample.value - b.sample.value) >
>             a.sample.error_bound + b.sample.error_bound + 1e-9) {
>       fail("two certified distances differ");
>     }
>     // A bound-only result never claims more distance than there is.
>     if (a.sample.status == Status::BoundOnly && b.sample.status == Status::Certified &&
>         std::fabs(a.sample.value) - a.sample.error_bound >
>             std::fabs(b.sample.value) + b.sample.error_bound + 1e-9) {
>       fail("a bound claims more distance than there is");
>     }
>   }
>   EXPECT_EQ(t.failures, 0) << label;
>   return t;
> }
>
> Vec3 placed(const Frame3& f, double scale, Vec3 q) {
>   return scale * (f.origin + q.x * f.x + q.y * f.y + q.z * f.z);
> }
> NodeId place(Graph& g, NodeId n, const Frame3& f, double scale) {
>   const NodeId moved = g.add(Kind::Transform, {n},
>                              {f.origin.x, f.origin.y, f.origin.z, f.x.x, f.x.y, f.x.z, f.y.x, f.y.y,
>                               f.y.z, f.z.x, f.z.y, f.z.z});
>   return scale == 1.0 ? moved : g.add(Kind::Scale, {moved}, {scale});
> }
>
> const char* const kSolids[] = {"box.stp",       "cylinder_seam.stp",  "torus.stp",
>                                "cone_apex.stp", "cone_bare_apex.stp", "bracket.stp",
>                                "box_void.stp",  "wedge.stp"};
>
> // ------------------------------------------------------------------------------- alone
> // A graph that is one imported solid gives the face set's own answer, with its status.
> TEST(SolidLeaf, AloneItAnswersAsItsFaceSet) {
>   for (const char* file : kSolids) {
>     const std::unique_ptr<Solid> s = load(file);
>     Graph g;
>     const NodeId leaf = g.add_face_set(ResourceId{s->set->info().id}, true, "part");
>     const Compiled c = fg::compile::compile(g, leaf, only(s->set));
>     ASSERT_TRUE(c.diagnostics.empty()) << file;
>     ASSERT_NE(c.program, nullptr);
>     EXPECT_EQ(c.program->face_sets.size(), 1U);
>     EXPECT_EQ(c.program->bounds, s->set->info().bounds) << file;
>     EXPECT_EQ(g.classify(leaf).outside, fg::DistanceKind::Exact);
>
>     std::mt19937_64 rng(kSeed + 1);
>     const std::vector<Vec3> points =
>         solid_points(*s->model, s->cloud, s->set->info().bounds, rng, full_tier() ? 20000 : 2000);
>     int failures = 0;
>     for (const Vec3& p : points) {
>       const FaceSetSample want = s->set->eval(p);
>       const Detail got = fg::eval::evaluate(*c.program, p);
>       const bool same =
>           got.field == want.value && got.distance == want.value &&
>           got.sample.status == Status::Certified && got.sample.value == want.value.mid() &&
>           got.sample.error_bound == want.value.rad() && got.sample.gradient == want.gradient &&
>           got.sample.patch.node() == leaf.v && got.sample.patch.face() == want.face &&
>           got.sample.patch.instance() == 0U && got.has_closest;
>       if (!same && ++failures <= 5) {
>         ADD_FAILURE() << file << ": the program and the face set differ at (" << p.x << ", " << p.y
>                       << ", " << p.z << ")";
>       }
>       // The closest point is a point of the surface, as near as the value says.
>       if (got.has_closest) {
>         const double reach = norm(p - got.closest.mid());
>         if (std::fabs(reach - std::fabs(got.sample.value)) > got.sample.error_bound + 1e-9 &&
>             ++failures <= 5) {
>           ADD_FAILURE() << file << ": the closest point is not at the stated distance";
>         }
>       }
>     }
>     EXPECT_EQ(failures, 0) << file;
>   }
> }
>
> // ------------------------------------------------------------------------------ placed
> // Turned, moved and scaled, the solid answers in world coordinates like its twin.
> TEST(SolidLeaf, PlacedAndScaledItAnswersLikeItsTwin) {
>   std::mt19937_64 rng(kSeed + 2);
>   for (const char* file : kSolids) {
>     const std::unique_ptr<Solid> s = load(file);
>     for (const double scale : {1.0, 2.5, 0.04}) {
>       const Frame3 frame = random_frame(rng, 80.0);
>       const Pair pair = both(*s, [&](Graph& g, NodeId n) { return place(g, n, frame, scale); });
>       ASSERT_NE(pair.solid, nullptr);
>       ASSERT_NE(pair.twin, nullptr);
>       std::vector<Vec3> points =
>           solid_points(*s->model, s->cloud, s->set->info().bounds, rng, full_tier() ? 6000 : 600);
>       for (Vec3& p : points) {
>         p = placed(frame, scale, p);
>       }
>       const std::string label = std::string(file) + " at scale " + std::to_string(scale);
>       const Tally t = compare(pair, points, label);
>       // A solid alone is exact on both sides wherever it is placed.
>       EXPECT_EQ(t.certified, t.points) << label;
>       EXPECT_LE(t.widest, 1e-9) << label;
>
>       // Identity, the surface point and the direction, in world coordinates.
>       int failures = 0;
>       for (const Vec3& p : points) {
>         const Detail d = fg::eval::evaluate(*pair.solid, p);
>         const auto fail = [&](const char* what) {
>           if (++failures <= 5) {
>             ADD_FAILURE() << label << ": " << what << " at (" << p.x << ", " << p.y << ", " << p.z
>                           << ")";
>           }
>         };
>         if (d.sample.patch.node() != pair.leaf.v || d.sample.patch.instance() == 0U) {
>           fail("the patch does not name the solid and its placement");
>         }
>         if (!d.has_closest) {
>           fail("no closest point");
>           continue;
>         }
>         const Vec3 q = d.closest.mid();
>         const double reach = norm(p - q);
>         if (std::fabs(reach - std::fabs(d.sample.value)) >
>             d.sample.error_bound + 1e-9 * (1.0 + scale)) {
>           fail("the closest point is not at the stated distance");
>         }
>         // It lies on the twin's surface, within the twin's own bound.
>         const Detail there = fg::eval::evaluate(*pair.twin, q);
>         if (there.sample.status == Status::Certified &&
>             std::fabs(there.sample.value) > there.sample.error_bound + 1e-8 * (1.0 + scale)) {
>           fail("the closest point is not on the surface");
>         }
>         // And the gradient points from it to the query point, on the side the sign names.
>         if (reach > 1e-3 * scale) {
>           const double side = d.sample.value > 0.0 ? 1.0 : -1.0;
>           if (dot(d.sample.gradient, (side / reach) * (p - q)) < 1.0 - 1e-6 ||
>               std::fabs(norm(d.sample.gradient) - 1.0) > 1e-9) {
>             fail("the gradient does not point away from the closest point");
>           }
>         }
>       }
>       EXPECT_EQ(failures, 0) << label;
>     }
>   }
> }
>
> // A placement that is not a rotation with a uniform scale is refused, as for a primitive.
> TEST(SolidLeaf, AShearedPlacementIsRefused) {
>   const std::unique_ptr<Solid> s = load("box.stp");
>   Graph g;
>   const NodeId leaf = g.add_face_set(ResourceId{s->set->info().id}, true);
>   const NodeId skew =
>       g.add(Kind::Transform, {leaf}, {0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.3, 0.0, 1.0});
>   const Compiled c = fg::compile::compile(g, skew, only(s->set));
>   EXPECT_EQ(c.program, nullptr);
>   ASSERT_FALSE(c.diagnostics.empty());
>   EXPECT_EQ(c.diagnostics[0].code, "compile.frame");
> }
>
> // ------------------------------------------------------------------------- in Booleans
> // The imported box with a hole drilled by a primitive cylinder and a primitive ball added at a
> // corner: the solid takes part in min, max and the witness check like any other leaf.
> TEST(SolidLeaf, InsideBooleansItBehavesLikeItsTwin) {
>   const std::unique_ptr<Solid> s = load("box.stp");
>   const Wrap wrap = [](Graph& g, NodeId n) {
>     const NodeId hole = cylinder_at(g, {20.0, 15.0, 0.0}, {0.0, 0.0, 1.0}, 5.0, -50.0, 50.0);
>     const NodeId drilled = g.add(Kind::Difference, {n, hole}, {});
>     const NodeId ball = moved(g, g.add(Kind::Sphere, {}, {12.0}), {40.0, 30.5, 12.7});
>     return g.add(Kind::Union, {drilled, ball}, {});
>   };
>   const Pair pair = both(*s, wrap);
>   ASSERT_NE(pair.solid, nullptr);
>   ASSERT_NE(pair.twin, nullptr);
>   std::mt19937_64 rng(kSeed + 3);
>   const int count = full_tier() ? 100000 : 5000;
>   std::vector<Vec3> points =
>       solid_points(*s->model, s->cloud, s->set->info().bounds, rng, count / 2);
>   for (int i = 0; i < count / 2; ++i) {
>     // Around the hole and the ball, where the Booleans matter.
>     const Vec3 centre = i % 2 == 0 ? Vec3{20.0, 15.0, 6.0} : Vec3{40.0, 30.5, 12.7};
>     points.push_back(centre + random_point(rng, 9.0));
>   }
>   const Tally t = compare(pair, points, "drilled box with a ball");
>   std::cout << "[   info   ] drilled box with a ball, " << t.points << " points: certified "
>             << t.certified << " with the imported box, " << t.twin_certified
>             << " with its twin; widest certified bound " << t.widest << " mm\n";
>   // The witness check does as well through the imported solid as through a primitive.
>   EXPECT_GE(t.certified, t.twin_certified * 98 / 100);
>   EXPECT_GT(t.certified, t.points / 2);
>
>   // Ranges over boxes hold every certified distance inside them.
>   int failures = 0;
>   for (int i = 0; i < (full_tier() ? 4000 : 400); ++i) {
>     const Vec3 centre = Vec3{20.0, 15.0, 6.0} + random_point(rng, 40.0);
>     const double half = std::pow(10.0, between(rng, -3.0, 1.0));
>     const Box3 box{centre - Vec3{half, half, half}, centre + Vec3{half, half, half}};
>     const Interval range = fg::eval::field_range(*pair.solid, IVec3(box));
>     for (int k = 0; k < 8; ++k) {
>       const Vec3 p = centre + random_point(rng, half);
>       const Detail d = fg::eval::evaluate(*pair.solid, p);
>       if ((d.field.hi() < range.lo() || d.field.lo() > range.hi()) && ++failures <= 5) {
>         ADD_FAILURE() << "the range of a box misses the field at a point inside it";
>       }
>     }
>   }
>   EXPECT_EQ(failures, 0);
> }
>
> // One solid used twice is one resource, two leaves and two placements.
> TEST(SolidLeaf, ASolidUsedTwiceIsSharedAndKeepsItsPlacements) {
>   const std::unique_ptr<Solid> s = load("cylinder_seam.stp");
>   Graph g;
>   const NodeId leaf = g.add_face_set(ResourceId{s->set->info().id}, true);
>   const NodeId a = moved(g, leaf, {0.0, 0.0, 0.0});
>   const NodeId b = moved(g, leaf, {100.0, 0.0, 0.0});
>   const NodeId root = g.add(Kind::Union, {a, b}, {});
>   const Compiled c = fg::compile::compile(g, root, only(s->set));
>   ASSERT_NE(c.program, nullptr);
>   EXPECT_EQ(c.program->face_sets.size(), 1U);
>   EXPECT_EQ(c.program->leaves.size(), 2U);
>   ASSERT_EQ(c.program->instances.size(), 3U);
>   // Near each copy the result names that copy, and the two are certified apart from each other.
>   const Vec3 near_a{5.0 + 9.0, -3.0, 10.0};
>   const Detail first = fg::eval::evaluate(*c.program, near_a);
>   const Detail second = fg::eval::evaluate(*c.program, near_a + Vec3{100.0, 0.0, 0.0});
>   EXPECT_EQ(first.sample.status, Status::Certified);
>   EXPECT_EQ(second.sample.status, Status::Certified);
>   EXPECT_NEAR(first.sample.value, 1.5, 1e-9);
>   EXPECT_NEAR(second.sample.value, 1.5, 1e-9);
>   EXPECT_EQ(first.sample.patch.face(), second.sample.patch.face());
>   EXPECT_NE(first.sample.patch.instance(), second.sample.patch.instance());
>   EXPECT_EQ(c.program->instances[first.sample.patch.instance()].path, std::vector<NodeId>{a});
>   EXPECT_EQ(c.program->instances[second.sample.patch.instance()].path, std::vector<NodeId>{b});
> }
>
> // ------------------------------------------------------------------- what is refused
> TEST(SolidLeaf, CompileSaysWhatIsWrongWithAResource) {
>   const std::unique_ptr<Solid> s = load("box.stp");
>   const std::unique_ptr<Solid> other = load("torus.stp");
>   Graph g;
>   const NodeId leaf = g.add_face_set(ResourceId{s->set->info().id}, true, "the box");
>   const auto code_of = [&](const fg::compile::Resources& resources) {
>     const Compiled c = fg::compile::compile(g, leaf, resources);
>     EXPECT_EQ(c.program, nullptr);
>     EXPECT_EQ(c.diagnostics.size(), 1U);
>     return c.diagnostics.empty() ? std::string() : c.diagnostics[0].code;
>   };
>   // Nothing supplies the solid.
>   EXPECT_EQ(code_of({}), "compile.resource");
>   EXPECT_EQ(code_of([](const ResourceId&) { return std::shared_ptr<const FaceSet>(); }),
>             "compile.resource");
>   // Another solid is supplied under its name.
>   EXPECT_EQ(code_of([&](const ResourceId&) { return other->set; }), "compile.resource");
>   // The message names the node.
>   const Compiled c = fg::compile::compile(g, leaf, {});
>   ASSERT_EQ(c.diagnostics.size(), 1U);
>   EXPECT_NE(c.diagnostics[0].message.find("the box"), std::string::npos);
>   EXPECT_EQ(c.diagnostics[0].entity_id, leaf.v);
> }
>
> // A node may not claim more than its solid can give: "exact" needs every face evaluated and a
> // closed shell. Stated as not exact, the same solid compiles and never certifies a wrong answer.
> TEST(SolidLeaf, ASolidThatIsNotExactMustSaySo) {
>   const std::unique_ptr<Solid> whole = load("bracket.stp");
>   const fg::io::ImportResult r = import_step("bracket_bspline.stp");
>   fg::Diagnostics diagnostics;
>   const std::shared_ptr<const FaceSet> set = FaceSet::build(
>       with_unevaluated_splines(r.parts.at(0).model), 0, whole->set->info().tolerance, diagnostics);
>   ASSERT_EQ(set->info().bound_only, 1U);
>   {
>     Graph g;
>     const NodeId leaf = g.add_face_set(ResourceId{set->info().id}, true);
>     const Compiled c = fg::compile::compile(g, leaf, only(set));
>     EXPECT_EQ(c.program, nullptr);
>     ASSERT_EQ(c.diagnostics.size(), 1U);
>     EXPECT_EQ(c.diagnostics[0].code, "compile.face_set");
>   }
>   Graph g;
>   const NodeId leaf = g.add_face_set(ResourceId{set->info().id}, false);
>   EXPECT_FALSE(g.classify(leaf).complete);
>   const Compiled c = fg::compile::compile(g, leaf, only(set));
>   ASSERT_NE(c.program, nullptr);
>   Graph full_graph;
>   const NodeId full_leaf = full_graph.add_face_set(ResourceId{whole->set->info().id}, true);
>   const Compiled full = fg::compile::compile(full_graph, full_leaf, only(whole->set));
>   ASSERT_NE(full.program, nullptr);
>
>   std::mt19937_64 rng(kSeed + 5);
>   const std::vector<Vec3> points = solid_points(
>       *whole->model, whole->cloud, whole->set->info().bounds, rng, full_tier() ? 20000 : 3000);
>   int certified = 0;
>   int unknown = 0;
>   int failures = 0;
>   for (const Vec3& p : points) {
>     const Detail a = fg::eval::evaluate(*c.program, p);
>     const Detail b = fg::eval::evaluate(*full.program, p);
>     if (a.sample.status == Status::Certified) {
>       ++certified;
>       if (std::fabs(a.sample.value - b.sample.value) >
>               a.sample.error_bound + b.sample.error_bound &&
>           ++failures <= 5) {
>         ADD_FAILURE() << "a certified result differs from the full solid";
>       }
>     } else {
>       ++unknown;
>       if (a.sample.status != Status::Unknown && ++failures <= 5) {
>         ADD_FAILURE() << "near a face that is not evaluated the status must be unknown";
>       }
>     }
>   }
>   EXPECT_EQ(failures, 0);
>   EXPECT_GT(certified, static_cast<int>(points.size()) / 2);
>   EXPECT_GT(unknown, static_cast<int>(points.size()) / 100);
> }
>
> // The witness check completes a result only on the side the point is known to be on (ARCHITECTURE
> // 6.2). Next to a face that is not evaluated the side is not known, and a surface point found
> // elsewhere then says only how far the surface is at most. Calling that certified gave answers
> // like "0, give or take 39.5 mm, certified" on a public propeller file (found after part 2d).
> TEST(SolidLeaf, AWitnessDoesNotCertifyAPointWhoseSideIsNotKnown) {
>   const std::unique_ptr<Solid> whole = load("bracket.stp");
>   const fg::io::ImportResult r = import_step("bracket_bspline.stp");
>   fg::Diagnostics diagnostics;
>   const std::shared_ptr<const FaceSet> set = FaceSet::build(
>       with_unevaluated_splines(r.parts.at(0).model), 0, whole->set->info().tolerance, diagnostics);
>   ASSERT_EQ(set->info().bound_only, 1U);
>   Graph g;
>   const NodeId leaf = g.add_face_set(ResourceId{set->info().id}, false);
>   // A ball above the bracket's leg, clear of it. Where the ball meets the bracket's field, the
>   // bracket is certain, so the ball's surface is a witness for points beside the face at x = 40
>   // that is not evaluated.
>   const NodeId ball = moved(g, g.add(Kind::Sphere, {}, {3.0}), {30.0, 12.0, 12.0});
>   const NodeId root = g.add(Kind::Union, {leaf, ball}, {});
>   const Compiled c = fg::compile::compile(g, root, only(set));
>   ASSERT_NE(c.program, nullptr);
>
>   std::mt19937_64 rng(kSeed + 7);
>   const int count = full_tier() ? 40000 : 4000;
>   int certified = 0;
>   int sided = 0;
>   int failures = 0;
>   for (int i = 0; i < count; ++i) {
>     // Half all around, half beside the face that is not evaluated.
>     const Vec3 p =
>         i % 2 == 0
>             ? Vec3{between(rng, -15.0, 60.0), between(rng, -15.0, 40.0), between(rng, -15.0, 48.0)}
>             : Vec3{between(rng, 38.0, 50.0), between(rng, -5.0, 30.0), between(rng, -5.0, 15.0)};
>     const Detail d = fg::eval::evaluate(*c.program, p);
>     const fg::eval::Sample& s = d.sample;
>     if (s.status != Status::Certified) {
>       continue;
>     }
>     ++certified;
>     if (std::fabs(s.value) > s.error_bound) {
>       ++sided;
>     } else if (s.error_bound > 1e-6 && ++failures <= 5) {
>       ADD_FAILURE() << "certified without a side at (" << p.x << ", " << p.y << ", " << p.z
>                     << "): " << s.value << " give or take " << s.error_bound << " mm";
>     }
>   }
>   EXPECT_EQ(failures, 0);
>   EXPECT_GT(certified, count / 4);
>   EXPECT_GE(sided, certified * 99 / 100);
> }
>
> // An open shell and a solid with a face that has no box compile when they say what they are,
> // and then promise nothing anywhere.
> TEST(SolidLeaf, AnOpenOrUnboundedSolidPromisesNothing) {
>   const fg::io::ImportResult open = import_step("box_missing_face.stp");
>   const fg::io::ImportResult swept = import_step("cylinder_swept.stp");
>   struct Case {
>     const char* what;
>     const fg::io::Part* part;
>     bool finite;
>   };
>   for (const Case& k : {Case{"open shell", &open.parts.at(0), true},
>                         Case{"swept surface without its curve", &swept.parts.at(0), false}}) {
>     SCOPED_TRACE(k.what);
>     fg::Diagnostics diagnostics;
>     const std::shared_ptr<const FaceSet> set =
>         FaceSet::build(with_unevaluated_splines(k.part->model), 0,
>                        k.part->check.solids.at(0).measured_tolerance, diagnostics);
>     Graph g;
>     const NodeId exact = g.add_face_set(ResourceId{set->info().id}, true);
>     EXPECT_EQ(fg::compile::compile(g, exact, only(set)).program, nullptr);
>     const NodeId leaf = g.add_face_set(ResourceId{set->info().id}, false);
>     const Compiled c = fg::compile::compile(g, leaf, only(set));
>     ASSERT_NE(c.program, nullptr);
>     EXPECT_EQ(c.program->bounds.is_finite(), k.finite);
>     std::mt19937_64 rng(kSeed + 6);
>     for (int i = 0; i < 300; ++i) {
>       const Detail d = fg::eval::evaluate(*c.program, random_point(rng, 60.0));
>       EXPECT_EQ(d.sample.status, Status::Unknown);
>       EXPECT_FALSE(d.has_closest);
>     }
>   }
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Memory_5]] - `imports` [EXTRACTED]
- [[Pair]] - `contains` [EXTRACTED]
- [[Solid_2]] - `contains` [EXTRACTED]
- [[TEST()_36]] - `contains` [EXTRACTED]
- [[Tally_3]] - `contains` [EXTRACTED]
- [[Wrap]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[both()_1]] - `contains` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[compare()_2]] - `contains` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[load()_2]] - `contains` [EXTRACTED]
- [[only()]] - `contains` [EXTRACTED]
- [[place()_1]] - `contains` [EXTRACTED]
- [[placed()_4]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225