---
source_file: "tests/boundary_test.cpp"
type: "code"
community: "Community 40"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# boundary_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/boundary_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp) · 280 lines

Recent commits:

- 2026-12-07 · `eea70728e` · Boundary: the faces, edges and corners of a designed part

Opening comment:

```cpp
// The table of a designed part (fieldgeom/boundary/table.h): against the design's own formula, and
// against the STEP version of the same part.
```

> [!abstract]- Full source (280 lines)
> ```cpp
> // The table of a designed part (fieldgeom/boundary/table.h): against the design's own formula, and
> // against the STEP version of the same part.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <fstream>
> #include <iostream>
> #include <iterator>
> #include <map>
> #include <random>
> #include <string>
> #include <vector>
>
> #include "brep_support.h"
> #include "fieldgeom/boundary/table.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/graph/shape.h"
>
> namespace {
>
> using fg::Vec3;
> using fg::eval::Status;
> using fg::graph::Graph;
> using fg::graph::Kind;
> using fg::graph::NodeId;
>
> std::shared_ptr<const fg::compile::Program> design(const std::string& name) {
>   std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/" + name + ".shape.json", std::ios::binary);
>   const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
>   fg::graph::Shape shape;
>   fg::Diagnostics diagnostics;
>   EXPECT_TRUE(fg::graph::from_json(text, shape, diagnostics)) << name;
>   return fg::compile::compile(shape.graph, shape.root).program;
> }
>
> // Half of the points anywhere around the part, half close to its surface.
> std::vector<Vec3> points_around(const fg::boundary::Table& t, int count) {
>   std::mt19937_64 rng(0x5eed'7ab1);
>   const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>   const fg::Box3 box = t.solid->info().bounds;
>   const Vec3 size = box.hi - box.lo;
>   const double more = 0.2 * std::max({size.x, size.y, size.z});
>   std::vector<Vec3> out;
>   for (int i = 0; i < count; ++i) {
>     Vec3 p = box.lo - Vec3{more, more, more} +
>              Vec3{unit() * (size.x + 2.0 * more), unit() * (size.y + 2.0 * more),
>                   unit() * (size.z + 2.0 * more)};
>     if (i % 2 == 1) {
>       const double near = more * std::pow(10.0, -5.0 * unit());
>       p = t.solid->eval(p).closest.mid() +
>           near * Vec3{2.0 * unit() - 1.0, 2.0 * unit() - 1.0, 2.0 * unit() - 1.0};
>     }
>     out.push_back(p);
>   }
>   return out;
> }
>
> // The formula knows the side of every point and never gives too large a distance. Where it can
> // certify its distance, the table has the same.
> void agrees_with_its_formula(const std::string& name, const fg::compile::Program& formula,
>                              const fg::boundary::Table& t) {
>   ASSERT_NE(t.program, nullptr) << name << ": " << t.why;
>   const fg::brep::FaceSetInfo& info = t.solid->info();
>   EXPECT_TRUE(info.closed) << name;
>   EXPECT_EQ(info.exact, info.faces) << name;
>   EXPECT_FALSE(info.inside_out) << name;
>   EXPECT_LE(info.tolerance, 2e-6) << name;
>   std::size_t wrong = 0;
>   std::size_t exact_before = 0;
>   std::size_t exact = 0;
>   const std::vector<Vec3> points = points_around(t, fg::test::full_tier() ? 100000 : 6000);
>   for (const Vec3& p : points) {
>     const fg::eval::Detail f = fg::eval::evaluate(formula, p);
>     const fg::eval::Sample s = fg::eval::evaluate(*t.program, p).sample;
>     const double allowed = s.error_bound + f.field.rad() + 1e-9;
>     const bool side = std::fabs(s.value) <= allowed || (s.value < 0.0) == (f.field.mid() < 0.0);
>     const bool bound = std::fabs(f.field.mid()) <= std::fabs(s.value) + allowed;
>     const bool same = f.sample.status != Status::Certified ||
>                       std::fabs(f.sample.value - s.value) <= allowed + f.sample.error_bound;
>     if (!(side && bound && same) && ++wrong <= 3) {
>       ADD_FAILURE() << name << " at (" << p.x << ", " << p.y << ", " << p.z << "): the formula "
>                     << f.sample.value << " (" << to_string(f.sample.status) << "), the table "
>                     << s.value << " +- " << s.error_bound;
>     }
>     exact_before += f.sample.status == Status::Certified ? 1 : 0;
>     exact += s.status == Status::Certified && s.error_bound <= 1e-3 ? 1 : 0;
>   }
>   EXPECT_EQ(wrong, 0U) << name;
>   EXPECT_GE(static_cast<double>(exact), 0.99 * static_cast<double>(points.size())) << name;
>   std::cout << "[ measured ] " << name << ": " << info.faces << " faces, " << t.model->edges.size()
>             << " edges, " << t.model->vertices.size() << " corners in " << 1e3 * t.seconds
>             << " ms; exact at " << exact << " of " << points.size() << " points, before at "
>             << exact_before << "\n";
> }
>
> TEST(Boundary, EveryDesignAgreesWithItsFormula) {
>   for (const char* name :
>        {"oracle/01-box", "oracle/02-cylinder", "oracle/03-box-through-hole",
>         "oracle/10-rect-pattern-holes", "oracle/11-circular-pattern-flange",
>         "oracle/12-mirror-feature", "oracle/13-combine-join", "oracle/14-combine-cut",
>         "oracle/15-combine-intersect", "oracle/18-hole-features", "oracle/38-coincident-cylinders",
>         "oracle/40-box-sphere-torus", "oracle/43-cut-splits-body", "shape/block_with_hole",
>         "shape/demo_block", "shape/milled_part", "shape/rounded_pocket"}) {
>     const auto formula = design(name);
>     ASSERT_NE(formula, nullptr) << name;
>     agrees_with_its_formula(name, *formula, fg::boundary::build(*formula));
>   }
> }
>
> // Edges that are no line, circle or ellipse: two holes of different size that cross, a hole beside
> // a ball, and a wall that cuts a ring.
> TEST(Boundary, EdgesWithoutAClosedFormAreFitted) {
>   Graph g;
>   const NodeId block = g.add(Kind::Box, {}, {40.0, 30.0, 20.0});
>   const NodeId down = g.add(Kind::Cylinder, {}, {10.0, 30.0});
>   const NodeId drill = g.add(Kind::Cylinder, {}, {6.0, 50.0});
>   const NodeId across =
>       g.add(Kind::Transform, {drill}, {0.0, 1.0, 2.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0});
>   const NodeId ball = g.add(Kind::Sphere, {}, {9.0});
>   const NodeId dent = g.add(Kind::Transform, {ball}, {7.0, 2.0, 10.0});
>   const NodeId holes = g.add(Kind::Difference, {block, down, across, dent}, {});
>   const NodeId ring = g.add(Kind::Torus, {}, {20.0, 6.0});
>   const NodeId wall = g.add(Kind::Box, {}, {40.0, 17.0, 20.0});
>   const NodeId cut = g.add(Kind::Intersection, {ring, wall}, {});
>   const auto a = fg::compile::compile(g, holes).program;
>   const auto b = fg::compile::compile(g, cut).program;
>   ASSERT_TRUE(a != nullptr && b != nullptr);
>   agrees_with_its_formula("crossing holes", *a, fg::boundary::build(*a));
>   agrees_with_its_formula("cut ring", *b, fg::boundary::build(*b));
> }
>
> // The pass mark of the item: no wrong answer against the STEP version of the same part, which Open
> // CASCADE wrote, and a distance within 0.001 mm at 99% of the points or more.
> TEST(Boundary, ADesignGivesTheDistancesOfItsStepVersion) {
>   const auto formula = design("shape/milled_part");
>   ASSERT_NE(formula, nullptr);
>   const fg::boundary::Table t = fg::boundary::build(*formula);
>   ASSERT_NE(t.program, nullptr) << t.why;
>   const fg::io::ImportResult step = fg::test::import_step("milled_part.stp");
>   ASSERT_EQ(step.parts.size(), 1U);
>   fg::Diagnostics diagnostics;
>   const auto solid = fg::brep::FaceSet::build(
>       step.parts[0].model, 0, step.parts[0].check.solids.at(0).measured_tolerance, diagnostics);
>   std::size_t wrong = 0;
>   std::size_t good = 0;
>   double worst = 0.0;
>   const std::vector<Vec3> points = points_around(t, 20000);
>   for (const Vec3& p : points) {
>     const fg::eval::Sample s = fg::eval::evaluate(*t.program, p).sample;
>     const fg::Interval right = solid->eval(p).value;
>     const double off = std::fabs(s.value - right.mid());
>     worst = std::max(worst, off);
>     wrong += s.status == Status::Certified && off > s.error_bound + right.rad() ? 1 : 0;
>     good += s.status == Status::Certified && off <= 1e-3 ? 1 : 0;
>   }
>   EXPECT_EQ(wrong, 0U);
>   EXPECT_GE(static_cast<double>(good), 0.99 * static_cast<double>(points.size()));
>   std::cout << "[ measured ] the design against its STEP version: " << good << " of "
>             << points.size() << " points within 0.001 mm, " << wrong
>             << " wrong, largest difference " << worst << " mm\n";
> }
>
> // Designs nobody would draw. Sizes and places are whole and half millimetres and most turns are
> // quarter turns, so that faces often coincide, touch or meet in one corner. A design may be
> // refused, but a table that is given must be right.
> TEST(Boundary, ATableOfARandomDesignIsRight) {
>   std::mt19937_64 rng(0x5eed'fa22);
>   const auto upto = [&rng](int n) { return static_cast<int>(rng() % static_cast<unsigned>(n)); };
>   const auto half = [&](int lo, int hi) { return 0.5 * (lo + upto(hi - lo + 1)); };
>   std::map<std::string, std::pair<int, std::string>> refused;
>   int given = 0;
>   std::size_t wrong = 0;
>   std::size_t asked = 0;
>   const int designs = fg::test::full_tier() ? 3000 : 150;
>   for (int n = 0; n < designs; ++n) {
>     Graph g;
>     NodeId shape;
>     const int pieces = 2 + upto(5);
>     for (int i = 0; i < pieces; ++i) {
>       NodeId piece;
>       switch (i == 0 ? upto(2) : upto(9)) {
>         case 0:
>         case 2:
>         case 3:
>           piece = g.add(Kind::Box, {}, {half(8, 40), half(8, 40), half(8, 40)});
>           break;
>         case 1:
>         case 4:
>         case 5:
>           piece = g.add(Kind::Cylinder, {}, {half(4, 30), half(8, 50)});
>           break;
>         case 6:
>           piece = g.add(Kind::Cone, {}, {half(0, 16), half(17, 30), half(8, 30)});
>           break;
>         case 7:
>           piece = g.add(Kind::Sphere, {}, {half(6, 30)});
>           break;
>         default:
>           piece = upto(2) == 0 ? g.add(Kind::Torus, {}, {half(20, 40), half(4, 14)})
>                                : g.add(Kind::Capsule, {}, {half(4, 16), half(8, 30)});
>           break;
>       }
>       if (i > 0) {
>         const double x = half(-16, 16);
>         const double y = upto(3) == 0 ? 0.0 : half(-16, 16);
>         const double z = half(-16, 16);
>         const int turn = upto(8);
>         const double a = turn == 7 ? 0.1 * upto(30) : 0.0;
>         const double c = std::cos(a);
>         const double s = std::sin(a);
>         if (turn < 4) {
>           piece = g.add(Kind::Transform, {piece}, {x, y, z});
>         } else if (turn == 4) {
>           piece = g.add(Kind::Transform, {piece},
>                         {x, y, z, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0});
>         } else if (turn == 5) {
>           piece = g.add(Kind::Transform, {piece},
>                         {x, y, z, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0});
>         } else {
>           piece = g.add(Kind::Transform, {piece}, {x, y, z, c, 0.0, -s, 0.0, 1.0, 0.0, s, 0.0, c});
>         }
>       }
>       const int how = upto(5);
>       shape = i == 0
>                   ? piece
>                   : g.add(how < 2 ? Kind::Union : (how < 4 ? Kind::Difference : Kind::Intersection),
>                           {shape, piece}, {});
>     }
>     const auto formula = fg::compile::compile(g, shape).program;
>     ASSERT_NE(formula, nullptr) << n;
>     const fg::boundary::Table t = fg::boundary::build(*formula);
>     if (t.program == nullptr) {
>       auto& [times, example] = refused[t.why.substr(0, t.why.find(" near "))];
>       if (++times <= 4)
>         example += " [" + std::to_string(n) + "] " + t.why.substr(t.why.find(" near ") + 1);
>       continue;
>     }
>     ++given;
>     for (const Vec3& p : points_around(t, t.model->splines.empty() ? 400 : 60)) {
>       const fg::eval::Detail f = fg::eval::evaluate(*formula, p);
>       const fg::eval::Sample s = fg::eval::evaluate(*t.program, p).sample;
>       const double allowed = s.error_bound + f.field.rad() + 1e-9;
>       const bool right =
>           (std::fabs(s.value) <= allowed || (s.value < 0.0) == (f.field.mid() < 0.0)) &&
>           std::fabs(f.field.mid()) <= std::fabs(s.value) + allowed &&
>           (f.sample.status != Status::Certified ||
>            std::fabs(f.sample.value - s.value) <= allowed + f.sample.error_bound);
>       ++asked;
>       if (!right && ++wrong <= 5) {
>         ADD_FAILURE() << "design " << n << " at (" << p.x << ", " << p.y << ", " << p.z
>                       << "): the formula " << f.sample.value << " (" << to_string(f.sample.status)
>                       << "), the table " << s.value << " +- " << s.error_bound;
>       }
>     }
>   }
>   EXPECT_EQ(wrong, 0U);
>   EXPECT_GE(given, designs * 8 / 10);
>   std::cout << "[ measured ] random designs: " << given << " of " << designs << " got a table, "
>             << wrong << " wrong answers at " << asked << " points\n";
>   for (const auto& [why, seen] : refused) {
>     std::cout << "[ measured ]   refused " << seen.first << ": " << why << seen.second << "\n";
>   }
> }
>
> TEST(Boundary, ADesignWithoutATableSaysWhy) {
>   for (const char* name : {"shape/one_of_everything", "shape/rc_chassis"}) {
>     const auto formula = design(name);
>     ASSERT_NE(formula, nullptr) << name;
>     const fg::boundary::Table t = fg::boundary::build(*formula);
>     EXPECT_EQ(t.program, nullptr) << name;
>     EXPECT_NE(t.why.find("offset"), std::string::npos) << name << ": " << t.why;
>   }
>   Graph g;
>   const auto half = fg::compile::compile(g, g.add(Kind::Plane, {}, {0.0, 0.0, 1.0, 5.0})).program;
>   ASSERT_NE(half, nullptr);
>   EXPECT_NE(fg::boundary::build(*half).why.find("no end"), std::string::npos);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[TEST()_19]] - `contains` [EXTRACTED]
- [[agrees_with_its_formula()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[design()]] - `contains` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[iterator]] - `imports` [EXTRACTED]
- [[map_5]] - `imports` [EXTRACTED]
- [[points_around()_1]] - `contains` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[string_92]] - `imports` [EXTRACTED]
- [[table.h]] - `imports` [EXTRACTED]
- [[vector_95]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40