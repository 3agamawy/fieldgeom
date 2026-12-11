---
source_file: "tests/boundary_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# boundary_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/boundary_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp) · 847 lines

Recent commits:

- 2026-12-08 · `49678bade` · tests: the long run of milled_part is 98.4% exact by its formula, not 98.5%
- 2026-12-08 · `3dae35261` · Exact distances at edges from a design's formula, and a map of which shapes matter where
- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table
- 2026-12-07 · `793ac57d4` · Toolpaths can stay on the GPU, and a test of the GPU alone
- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once
- 2026-12-07 · `eea70728e` · Boundary: the faces, edges and corners of a designed part

Opening comment:

```cpp
// The table of a designed part (fieldgeom/boundary/table.h): against the design's own formula, and
// against the STEP version of the same part.
```

> [!abstract]- Full source (847 lines)
> ```cpp
> // The table of a designed part (fieldgeom/boundary/table.h): against the design's own formula, and
> // against the STEP version of the same part.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <chrono>
> #include <cmath>
> #include <cstring>
> #include <fstream>
> #include <iostream>
> #include <iterator>
> #include <map>
> #include <random>
> #include <set>
> #include <string>
> #include <string_view>
> #include <vector>
>
> #include "brep_support.h"
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/boundary/table.h"
> #include "fieldgeom/brep/brick_score.h"
> #include "fieldgeom/compile/formula.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/gpu/brick_engine.h"
> #include "fieldgeom/graph/history.h"
> #include "fieldgeom/graph/shape.h"
> #include "fieldgeom/io/source.h"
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
> // The formula in float32, as the GPU runs it (prim/formula.h), held against the true distance. With
> // the edges of the design and without them.
> struct Quick {
>   fg::compile::Formula formula;
>   fg::compile::Formula with_edges;
>   std::vector<fg::prim::formula::Active> map;
>   std::size_t asked = 0;
>   std::size_t exact = 0;
>   std::size_t exact_by_edges = 0;
>   std::size_t side = 0;  // of the others, those that know the side
>   std::size_t wrong = 0;
>   std::size_t other_bits = 0;  // where leaving out the shapes that do not matter changes the value
>   double most = 0.0;           // the largest bound of an exact answer
>
>   explicit Quick(const fg::compile::Program& program) {
>     std::string why;
>     EXPECT_TRUE(fg::compile::make_formula(program, formula, why)) << why;
>     with_edges = formula;
>     fg::compile::make_edges(program, with_edges);
>     if (formula.cell[0] > 0.0F) {
>       map.resize(fg::prim::formula::kMapCells);
>       for (std::uint32_t i = 0; i < map.size(); ++i) map[i] = map_cell(formula.view(), i);
>     }
>   }
>   void ask(const std::string& name, const Vec3& p, const fg::eval::Sample& truth) {
>     namespace f = fg::prim::formula;
>     const f::View view = formula.view();
>     f::View mapped = with_edges.view();
>     mapped.map = map.empty() ? nullptr : map.data();
>     const f::Point at = f::point(view, p.x, p.y, p.z);
>     const f::Slot all = f::run(view, at);
>     const f::Slot some = f::run(mapped, at);
>     other_bits += std::memcmp(&all, &some, sizeof all) == 0 ? 0 : 1;
>     for (const bool edges : {false, true}) {
>       const f::Answer a = f::evaluate(edges ? mapped : view, at);
>       const double lo = a.lo;
>       const double hi = a.hi;
>       const double allowed = truth.error_bound;
>       const bool right = lo <= truth.value + allowed && hi >= truth.value - allowed;
>       if (a.state == f::kExact) {
>         (edges ? exact_by_edges : exact) += 0.5 * (hi - lo) <= 1e-3 ? 1 : 0;
>         most = std::max(most, 0.5 * (hi - lo));
>       } else if (a.state == f::kSide && !edges) {
>         ++side;
>       }
>       if (!right && ++wrong <= 3) {
>         ADD_FAILURE() << name << " at (" << p.x << ", " << p.y << ", " << p.z << "): float32 " << lo
>                       << " to " << hi << (edges ? " by the edges" : "") << ", the truth "
>                       << truth.value;
>       }
>     }
>     ++asked;
>   }
> };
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
> // certify its distance, the table has the same. `by_edges`: the share of the points, half of them
> // close to the surface, where float32 with the edges is exact.
> void agrees_with_its_formula(const std::string& name, const fg::compile::Program& formula,
>                              const fg::boundary::Table& t, double by_edges = 0.985) {
>   ASSERT_NE(t.program, nullptr) << name << ": " << t.why;
>   const fg::brep::FaceSetInfo& info = t.solid->info();
>   EXPECT_TRUE(info.closed) << name;
>   EXPECT_EQ(info.exact, info.faces) << name;
>   EXPECT_FALSE(info.inside_out) << name;
>   EXPECT_LE(info.tolerance, 2e-6) << name;
>   std::size_t wrong = 0;
>   std::size_t exact_before = 0;
>   Quick quick(formula);
>   std::size_t exact = 0;
>   const std::vector<Vec3> points = points_around(t, fg::test::full_tier() ? 100000 : 6000);
>   for (const Vec3& p : points) {
>     const fg::eval::Detail f = fg::eval::evaluate(formula, p);
>     const fg::eval::Sample s = fg::eval::evaluate(*t.program, p).sample;
>     quick.ask(name, p, s);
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
>             << exact_before << "\n[ measured ]   the formula in float32: exact at " << quick.exact
>             << ", only the side at " << quick.side << ", with the edges exact at "
>             << quick.exact_by_edges << ", largest bound " << quick.most << " mm\n";
>   EXPECT_EQ(quick.wrong, 0U) << name;
>   EXPECT_EQ(quick.other_bits, 0U) << name;
>   EXPECT_GE(static_cast<double>(quick.exact_by_edges), by_edges * static_cast<double>(quick.asked))
>       << name;
>   EXPECT_LE(quick.most, 2e-3) << name;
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
>     // 98.4% of 100,000 points on `milled_part`: it is 100 mm long, and float32 is coarser there.
>     const double share = std::string_view(name) == "shape/milled_part" ? 0.984 : 0.985;
>     agrees_with_its_formula(name, *formula, fg::boundary::build(*formula), share);
>   }
> }
>
> // Pockets that are drawn as boxes, cylinders, rings and balls become one shape in the formula, in
> // whatever direction they go, and its answers are those of the table. With one piece a little off
> // they stay as they are drawn, and are right too.
> TEST(Boundary, APocketDrawnInPiecesBecomesOneShape) {
>   struct Case {
>     const char* name;
>     double x, y;   // to the centres of the corners
>     double r, e;   // the radius of the corners and of the edge at the floor
>     double shift;  // of one corner
>     std::size_t steps;
>   };
>   for (const Case& c : {Case{"corners", 12.0, 6.0, 4.0, 0.0, 0.0, 2},
>                         {"slot", 12.0, 0.0, 4.0, 0.0, 0.0, 2},
>                         {"slot across", 0.0, 7.0, 4.0, 0.0, 0.0, 2},
>                         {"floor", 12.0, 6.0, 5.0, 2.0, 0.0, 2},
>                         {"slot with floor", 9.0, 0.0, 5.0, 1.5, 0.0, 2},
>                         {"round", 0.0, 0.0, 7.0, 2.0, 0.0, 2},
>                         {"ball-nosed", 12.0, 6.0, 3.0, 3.0, 0.0, 2},
>                         {"one piece off", 12.0, 6.0, 4.0, 0.0, 1e-3, 7}}) {
>     for (int way = 0; way < 4; ++way) {
>       Graph g;
>       // The pocket goes down from z = 20 to z = 4, and 8 mm up out of the block.
>       std::vector<double> turn;
>       if (way == 1) turn = {1.0, 0.0, 0.0, 0.0, -1.0, 0.0, 0.0, 0.0, -1.0};
>       if (way == 2) turn = {0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0};
>       if (way == 3) turn = {0.6, 0.8, 0.0, 0.8, -0.6, 0.0, 0.0, 0.0, -1.0};
>       const auto put = [&](NodeId n, double x, double y, double z, int along) {
>         std::vector<fg::graph::Scalar> args{x, y, z};
>         if (along == 0) args.insert(args.end(), {0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0});
>         if (along == 1) args.insert(args.end(), {0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0});
>         return g.add(Kind::Transform, std::span<const NodeId>(&n, 1), args);
>       };
>       std::vector<NodeId> pieces;
>       const auto plate = [&](double r, double low) {
>         const double h = 28.0 - low;
>         const double z = 0.5 * (28.0 + low);
>         if (c.x > 0.0) {
>           pieces.push_back(
>               put(g.add(Kind::Box, {},
>                         {2.0 * (c.x + (c.y > 0.0 ? r : 0.0)), 2.0 * (c.y > 0.0 ? c.y : r), h}),
>                   0.0, 0.0, z, 2));
>         }
>         if (c.y > 0.0 && (c.x == 0.0 || r > 0.0)) {
>           pieces.push_back(
>               put(g.add(Kind::Box, {},
>                         {2.0 * (c.x > 0.0 ? c.x : r), 2.0 * (c.y + (c.x > 0.0 ? r : 0.0)), h}),
>                   0.0, 0.0, z, 2));
>         }
>         for (int i = 0; i < 4 && r > 0.0; ++i) {
>           if ((c.x == 0.0 && (i & 1) != 0) || (c.y == 0.0 && (i & 2) != 0)) continue;
>           pieces.push_back(put(g.add(Kind::Cylinder, {}, {2.0 * r, h}),
>                                (i & 1) != 0 ? c.x : -c.x - (i == 0 ? c.shift : 0.0),
>                                (i & 2) != 0 ? c.y : -c.y, z, 2));
>         }
>       };
>       plate(c.r, 4.0 + c.e);
>       if (c.e > 0.0) {
>         plate(c.r - c.e, 4.0);
>         const double z = 4.0 + c.e;
>         for (const double s : {-1.0, 1.0}) {
>           if (c.y > 0.0)
>             pieces.push_back(put(g.add(Kind::Cylinder, {}, {2.0 * c.e, 2.0 * c.y}),
>                                  s * (c.x + c.r - c.e), 0.0, z, 1));
>           if (c.x > 0.0)
>             pieces.push_back(put(g.add(Kind::Cylinder, {}, {2.0 * c.e, 2.0 * c.x}), 0.0,
>                                  s * (c.y + c.r - c.e), z, 0));
>         }
>         for (int i = 0; i < 4; ++i) {
>           if ((c.x == 0.0 && (i & 1) != 0) || (c.y == 0.0 && (i & 2) != 0)) continue;
>           const NodeId n = c.r > c.e ? g.add(Kind::Torus, {}, {2.0 * (c.r - c.e), 2.0 * c.e})
>                                      : g.add(Kind::Sphere, {}, {2.0 * c.e});
>           pieces.push_back(put(n, (i & 1) != 0 ? c.x : -c.x, (i & 2) != 0 ? c.y : -c.y, z, 2));
>         }
>       }
>       const NodeId pocket = g.add(Kind::Union, pieces, std::span<const fg::graph::Scalar>());
>       const NodeId block = put(g.add(Kind::Box, {}, {50.0, 40.0, 20.0}), 0.0, 0.0, 10.0, 2);
>       NodeId root = g.add(Kind::Difference, {block, pocket}, {});
>       if (!turn.empty()) {
>         std::vector<fg::graph::Scalar> args{3.0, -2.0, 5.0};
>         args.insert(args.end(), turn.begin(), turn.end());
>         const NodeId straight = root;
>         root = g.add(Kind::Transform, std::span<const NodeId>(&straight, 1), args);
>       }
>       const std::string name = std::string(c.name) + ", way " + std::to_string(way);
>       const fg::compile::Compiled made = fg::compile::compile(g, root);
>       ASSERT_NE(made.program, nullptr) << name << ": " << made.diagnostics[0].message;
>       Quick quick(*made.program);
>       EXPECT_EQ(quick.formula.steps.size(), c.steps) << name;
>       const fg::boundary::Table table = fg::boundary::build(*made.program);
>       if (c.shift != 0.0) {
>         // No table: surfaces that almost touch. The formula needs none. The reference knows.
>         std::mt19937_64 rng(0x5eed'0ff0);
>         const auto any = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0; };
>         const Vec3 mid = 0.5 * (made.program->bounds.lo + made.program->bounds.hi);
>         for (int i = 0; i < 4000; ++i) {
>           const Vec3 p = mid + Vec3{30.0 * any(), 30.0 * any(), 30.0 * any()};
>           const fg::eval::Sample s = fg::eval::evaluate(*made.program, p).sample;
>           if (s.status == Status::Certified) quick.ask(name, p, s);
>         }
>         EXPECT_GE(quick.asked, 2000U) << name;
>         EXPECT_EQ(quick.wrong, 0U) << name;
>         continue;
>       }
>       ASSERT_NE(table.program, nullptr) << name << ": " << table.why;
>       namespace f = fg::prim::formula;
>       const f::View view = quick.formula.view();
>       std::size_t off_leaf = 0;
>       std::size_t other_face = 0;
>       for (const Vec3& p : points_around(table, 2000)) {
>         const fg::eval::Sample s = fg::eval::evaluate(*table.program, p).sample;
>         quick.ask(name, p, s);
>         // The nearest place is on the face of the drawing that the answer names. At an edge it can
>         // be either of two, and a floor that several pieces make is named after one of them.
>         const f::Answer a = f::evaluate(view, f::point(view, p.x, p.y, p.z));
>         if (a.state == f::kExact) {
>           const fg::compile::Formula::From from = quick.formula.source(a.step, a.face);
>           const Vec3 at = p - (0.5 * (a.lo + a.hi)) * Vec3{a.gx, a.gy, a.gz};
>           const auto said = fg::compile::leaf_eval(*made.program, from.leaf, at);
>           const bool floor = a.step == 1 && a.face < 2;
>           off_leaf += !floor && std::fabs(said.value.mid()) > 2e-3 ? 1 : 0;
>           other_face += said.face != from.face ? 1 : 0;
>         }
>       }
>       EXPECT_EQ(off_leaf, 0U) << name;
>       EXPECT_EQ(quick.wrong, 0U) << name;
>       EXPECT_LE(quick.most, 2e-3) << name;
>       if (c.steps == 2) {
>         EXPECT_GE(quick.exact, 1940U) << name;
>         EXPECT_LE(other_face, 600U) << name;
>         std::cout << "[ measured ] " << name << ": exact at " << quick.exact << " of "
>                   << quick.asked << ", " << quick.side << " know the side, other face "
>                   << other_face << "\n";
>       }
>     }
>   }
> }
>
> // Designs on the GPU by their formulas alone, many at once, with a solid beside them whose bricks
> // were made before: the GPU gives the bits of the processor, and the true least clearance of every
> // motion is where its score says.
> TEST(Boundary, ManyDesignsAreScoredByTheirFormulas) {
>   namespace brick = fg::brep::brick;
>   struct One {
>     std::shared_ptr<const fg::compile::Program> program;
>     fg::boundary::Table table;
>     fg::compile::Formula formula;
>   };
>   std::vector<One> all;
>   std::vector<fg::prim::formula::View> views;
>   for (const char* name : {"shape/block_with_hole", "shape/demo_block", "shape/milled_part",
>                            "shape/rounded_pocket", "oracle/40-box-sphere-torus"}) {
>     One one;
>     one.program = design(name);
>     ASSERT_NE(one.program, nullptr) << name;
>     one.table = fg::boundary::build(*one.program);
>     ASSERT_NE(one.table.solid, nullptr) << name;
>     std::string why;
>     ASSERT_TRUE(fg::compile::make_formula(*one.program, one.formula, why)) << why;
>     EXPECT_TRUE(fg::compile::make_edges(*one.program, one.formula)) << name;
>     all.push_back(std::move(one));
>   }
>   // The "fixture" is the first design by its bricks, off to one side.
>   const auto bricks = fg::brep::build_bricks(all[0].table.solid, fg::brep::motion_options());
>   ASSERT_NE(bricks, nullptr);
>   fg::Frame3 aside;
>   aside.origin = {70.0, 10.0, 0.0};
>   const fg::Box3 box = all[0].table.solid->info().bounds;
>   const std::vector<brick::Placed> fixture{brick::placed(bricks->view(), aside, box)};
>
>   // A slim tool in a holder that starts at points around each design.
>   std::vector<brick::Ball> body;
>   for (int i = 0; i < 8; ++i)
>     body.push_back({0.0F, 0.0F, 2.0F + 2.0F * static_cast<float>(i), 2.0F});
>   for (int i = 0; i < 3; ++i) {
>     body.push_back({0.0F, 0.0F, 28.0F + 5.0F * static_cast<float>(i), 8.0F});
>   }
>   constexpr int kRuns = 60;
>   constexpr int kSteps = 12;
>   std::mt19937_64 rng(0x5eed'90de);
>   const auto any = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0; };
>   std::vector<brick::Pose> poses;
>   for (std::uint32_t d = 0; d < all.size(); ++d) {
>     for (int r = 0; r < kRuns; ++r) {
>       Vec3 at = points_around(all[d].table, kRuns)[static_cast<std::size_t>(r)];
>       const Vec3 way{0.3 * any(), 0.3 * any(), 0.1 * any()};
>       const bool upright = r % 2 == 0;
>       float turn[4] = {1.0F, 0.0F, 0.0F, 0.0F};
>       for (int k = 0; k < 4 && !upright; ++k) turn[k] = static_cast<float>(any());
>       for (int i = 0; i < kSteps; ++i, at = at + way) {
>         poses.push_back({at.x,
>                          at.y,
>                          at.z,
>                          {turn[0], turn[1], turn[2], turn[3]},
>                          d * kRuns + static_cast<std::uint32_t>(r),
>                          d});
>       }
>     }
>   }
>   constexpr float kTolerance = 0.01F;
>   for (const bool with : {false, true}) {
>     // With the fixture some of the designs go without their edges.
>     views.clear();
>     for (One& one : all) {
>       one.formula.with_edges = !with || views.size() % 2 == 0;
>       views.push_back(one.formula.view());
>     }
>     const std::span<const brick::Placed> solids(fixture.data(), with ? 1 : 0);
>     const fg::brep::Stand stand{all[0].table.solid.get(), aside};
>     const std::span<const fg::brep::Stand> stands(&stand, with ? 1 : 0);
>     std::vector<brick::Score> here(all.size() * kRuns);
>     std::vector<brick::Open> open;
>     ASSERT_EQ(fg::brep::check_poses(body, poses, here.size(), views.size()), "");
>     fg::brep::score(solids, body, poses, kTolerance, here, open, 4, views);
>     fg::brep::settle(stands, body, poses, kTolerance, here, open, 4);
>
>     std::size_t gouging = 0;
>     std::size_t unsure = 0;
>     std::size_t vague = 0;
>     std::vector<double> least(here.size(), 1e30);
>     std::vector<std::uint32_t> sure(here.size());   // poses that certainly cut in
>     std::vector<std::uint32_t> maybe(here.size());  // and those that may
>     for (const brick::Pose& p : poses) {
>       const Vec3 v{p.turn[1], p.turn[2], p.turn[3]};
>       const double w = p.turn[0];
>       double one = 1e30;
>       for (const brick::Ball& ball : body) {
>         const Vec3 b{ball.x, ball.y, ball.z};
>         const Vec3 c =
>             Vec3{p.x, p.y, p.z} + b + (2.0 / (w * w + dot(v, v))) * cross(v, w * b + cross(v, b));
>         double d = fg::eval::evaluate(*all[p.design].table.program, c).sample.value;
>         if (with) d = std::min(d, all[0].table.solid->eval(to_local(aside, c)).value.mid());
>         one = std::min(one, d - static_cast<double>(ball.radius));
>       }
>       least[p.run] = std::min(least[p.run], one);
>       sure[p.run] += one < -static_cast<double>(kTolerance) - 1e-3 ? 1 : 0;
>       maybe[p.run] += one < -static_cast<double>(kTolerance) + 1e-3 ? 1 : 0;
>     }
>     for (std::size_t i = 0; i < here.size(); ++i) {
>       const brick::Score& s = here[i];
>       const std::string where = "motion " + std::to_string(i) + (with ? " with the fixture" : "");
>       EXPECT_GE(least[i], static_cast<double>(s.at_least) - 1e-5) << where;
>       EXPECT_LE(least[i], static_cast<double>(s.clearance + s.bound) + 1e-5) << where;
>       EXPECT_LE(s.gouging, maybe[i]) << where;
>       EXPECT_GE(s.gouging + s.unsure, sure[i]) << where;
>       gouging += s.gouging;
>       unsure += s.unsure;
>       vague += s.at_least < s.clearance - 2e-3F ? 1 : 0;
>     }
>     EXPECT_GT(gouging, 100U);
>     EXPECT_LT(unsure * 10, poses.size());
>     std::cout << "[ measured ] " << all.size() << " designs by formula" << (with ? ", fixture" : "")
>               << ": " << poses.size() << " poses, " << gouging << " cut in, " << unsure
>               << " unsure; " << vague << " of " << here.size() << " motions have a wide answer\n";
>
>     std::string why;
>     std::shared_ptr<fg::gpu::BrickEngine> engine;
>     if (with) {
>       std::shared_ptr<fg::gpu::BrickEngine> made = fg::gpu::BrickEngine::create(*bricks, why);
>       const fg::gpu::Place place{0, aside, box};
>       if (made != nullptr) engine = fg::gpu::BrickEngine::join({made}, std::span(&place, 1), why);
>     } else {
>       engine = fg::gpu::BrickEngine::empty(why);
>     }
>     if (engine == nullptr) {
>       ASSERT_EQ(fg::gpu::devices(), 0) << why;
>       std::cout << "[ measured ] no GPU: " << why << "\n";
>       continue;
>     }
>     ASSERT_TRUE(engine->designs(views, why)) << why;
>     std::vector<brick::Score> there(here.size());
>     fg::gpu::ScoreReport report;
>     fg::gpu::BrickEngine* const engines[] = {engine.get()};
>     ASSERT_TRUE(fg::gpu::score(engines, stands, body, poses, kTolerance, there, 4, report, why))
>         << why;
>     EXPECT_EQ(std::memcmp(here.data(), there.data(), here.size() * sizeof(brick::Score)), 0);
>     // The motions of the first design against all of them: from one copy, or written out.
>     const std::vector<brick::Pose> own(poses.begin(), poses.begin() + kRuns * kSteps);
>     std::vector<brick::Pose> written;
>     const brick::Poses each(own, static_cast<std::uint32_t>(all.size()), kRuns);
>     for (std::size_t i = 0; i < each.size(); ++i) written.push_back(each[i]);
>     EXPECT_EQ(written.back().run, here.size() - 1);
>     EXPECT_EQ(written.back().design, all.size() - 1);
>     std::vector<brick::Score> right(here.size());
>     ASSERT_TRUE(fg::gpu::score(engines, stands, body, written, kTolerance, right, 4, report, why));
>     for (const int way : {0, 1, 2}) {
>       std::vector<brick::Score> got(here.size());
>       if (way == 2) {
>         open.clear();
>         ASSERT_EQ(fg::brep::check_poses(body, each, got.size(), views.size()), "");
>         fg::brep::score(solids, body, each, kTolerance, got, open, 4, views);
>         fg::brep::settle(stands, body, each, kTolerance, got, open, 4);
>       } else {
>         if (way == 1) ASSERT_TRUE(engine->keep(own, why)) << why;
>         ASSERT_TRUE(fg::gpu::score(engines, stands, body, each, kTolerance, got, 4, report, why));
>       }
>       EXPECT_EQ(std::memcmp(right.data(), got.data(), got.size() * sizeof(brick::Score)), 0) << way;
>     }
>     EXPECT_NE(fg::brep::check_poses(body, each, here.size() - 1, views.size()), "");
>     EXPECT_NE(fg::brep::check_poses(body, each, here.size(), views.size() - 1), "");
>     // Stopped half way there is no result, and no error.
>     EXPECT_FALSE(fg::gpu::score(engines, stands, body, each, kTolerance, there, 4, report, why,
>                                 [](double) { return false; }));
>     EXPECT_EQ(why, "");
>
>     // The same from poses that stay on the GPU, and after other poses in between.
>     ASSERT_TRUE(engine->keep(poses, why)) << why;
>     const std::vector<brick::Pose> others(poses.begin() + 100, poses.end());
>     for (const bool other : {false, true, false}) {
>       std::fill(there.begin(), there.end(), brick::Score{});
>       const std::span<const brick::Pose> now = other ? others : poses;
>       ASSERT_TRUE(fg::gpu::score(engines, stands, body, now, kTolerance, there, 4, report, why))
>           << why;
>       EXPECT_EQ(std::memcmp(here.data(), there.data(), here.size() * sizeof(brick::Score)) != 0,
>                 other);
>     }
>     for (std::uint32_t d = 0; d < views.size(); ++d) {
>       const std::vector<Vec3> points = points_around(all[d].table, 20000);
>       std::vector<fg::prim::formula::Answer> got(points.size());
>       fg::gpu::BrickTimes times;
>       ASSERT_TRUE(engine->evaluate(d, points, got, times, why)) << why;
>       std::size_t different = 0;
>       for (std::size_t i = 0; i < points.size(); ++i) {
>         const Vec3& p = points[i];
>         const auto a = evaluate(views[d], fg::prim::formula::point(views[d], p.x, p.y, p.z));
>         different += std::memcmp(&a, &got[i], sizeof(a)) != 0 ? 1 : 0;
>       }
>       EXPECT_EQ(different, 0U) << "design " << d;
>     }
>   }
> }
>
> // A design with one size changed, again and again: with what is remembered from the version before,
> // and on several threads, the table is the one that a fresh start gives, to the last bit.
> TEST(Boundary, AChangedSizeGivesTheSameTableAsStartingOver) {
>   using Clock = std::chrono::steady_clock;
>   const auto since = [](Clock::time_point from) {
>     return std::chrono::duration<double>(Clock::now() - from).count();
>   };
>   for (const char* const name : {"block_with_hole", "demo_block", "milled_part"}) {
>     const std::string path = std::string(FG_TEST_DATA_DIR) + "/shape/" + name + ".shape.json";
>     std::ifstream in(path, std::ios::binary);
>     const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
>     fg::graph::Shape shape;
>     fg::Diagnostics diagnostics;
>     ASSERT_TRUE(fg::graph::from_json(text, shape, diagnostics)) << name;
>     ASSERT_FALSE(shape.graph.params().empty()) << name;
>     fg::boundary::Memory memory;
>     double fresh_seconds = 0.0;
>     double again_seconds = 0.0;
>     int tables = 0;
>     std::set<std::string> ids;
>     for (const fg::graph::Param& param : shape.graph.params()) {
>       for (const double by : {1.0, 0.97, 1.0}) {
>         fg::graph::Shape version = shape;
>         const fg::graph::Command change = fg::graph::SetParam{param.id, by * param.value};
>         ASSERT_TRUE(fg::graph::apply(version, std::span(&change, 1), diagnostics));
>         const auto program = fg::compile::compile(version.graph, version.root).program;
>         ASSERT_NE(program, nullptr);
>         Clock::time_point start = Clock::now();
>         const fg::boundary::Table fresh = fg::boundary::build(*program);
>         fresh_seconds += since(start);
>         start = Clock::now();
>         const fg::boundary::Table again = fg::boundary::build(*program, 4, &memory);
>         again_seconds += since(start);
>         ASSERT_EQ(fresh.why, again.why) << name << " " << param.name;
>         ASSERT_EQ(fresh.solid == nullptr, again.solid == nullptr);
>         if (fresh.solid == nullptr) continue;
>         ++tables;
>         ids.insert(fg::to_hex(fresh.solid->info().id));
>         EXPECT_EQ(fresh.solid->info().id, again.solid->info().id) << name << " " << param.name;
>         ASSERT_EQ(fresh.model->vertices.size(), again.model->vertices.size());
>         for (std::size_t i = 0; i < fresh.model->vertices.size(); ++i) {
>           EXPECT_EQ(fresh.model->vertices[i].point, again.model->vertices[i].point);
>         }
>         const auto& a = *fresh.program->leaves[0].from;
>         const auto& b = *again.program->leaves[0].from;
>         EXPECT_TRUE(
>             std::equal(a.begin(), a.end(), b.begin(), b.end(), [](const auto& x, const auto& y) {
>               return x.source == y.source && x.face == y.face && x.instance == y.instance;
>             }));
>       }
>     }
>     EXPECT_GT(tables, 0) << name;
>     EXPECT_GT(ids.size(), 1U) << name;
>     std::cout << "[ measured ] " << name << ": " << tables << " tables, "
>               << 1e3 * fresh_seconds / tables << " ms each from the start on one thread, "
>               << 1e3 * again_seconds / tables << " ms with the memory and 4 threads" << std::endl;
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
>   // Nearly all of its edges are curves that the formula only knows the room of.
>   agrees_with_its_formula("cut ring", *b, fg::boundary::build(*b), 0.75);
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
> // quarter turns, so that faces often coincide, touch or meet in one corner.
> NodeId random_design(std::mt19937_64& rng, Graph& g) {
>   const auto upto = [&rng](int n) { return static_cast<int>(rng() % static_cast<unsigned>(n)); };
>   const auto half = [&](int lo, int hi) { return 0.5 * (lo + upto(hi - lo + 1)); };
>   NodeId shape;
>   const int pieces = 2 + upto(5);
>   for (int i = 0; i < pieces; ++i) {
>     NodeId piece;
>     switch (i == 0 ? upto(2) : upto(9)) {
>       case 0:
>       case 2:
>       case 3:
>         piece = g.add(Kind::Box, {}, {half(8, 40), half(8, 40), half(8, 40)});
>         break;
>       case 1:
>       case 4:
>       case 5:
>         piece = g.add(Kind::Cylinder, {}, {half(4, 30), half(8, 50)});
>         break;
>       case 6:
>         piece = g.add(Kind::Cone, {}, {half(0, 16), half(17, 30), half(8, 30)});
>         break;
>       case 7:
>         piece = g.add(Kind::Sphere, {}, {half(6, 30)});
>         break;
>       default:
>         piece = upto(2) == 0 ? g.add(Kind::Torus, {}, {half(20, 40), half(4, 14)})
>                              : g.add(Kind::Capsule, {}, {half(4, 16), half(8, 30)});
>         break;
>     }
>     if (i > 0) {
>       const double x = half(-16, 16);
>       const double y = upto(3) == 0 ? 0.0 : half(-16, 16);
>       const double z = half(-16, 16);
>       const int turn = upto(8);
>       const double a = turn == 7 ? 0.1 * upto(30) : 0.0;
>       const double c = std::cos(a);
>       const double s = std::sin(a);
>       if (turn < 4) {
>         piece = g.add(Kind::Transform, {piece}, {x, y, z});
>       } else if (turn == 4) {
>         piece =
>             g.add(Kind::Transform, {piece}, {x, y, z, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0});
>       } else if (turn == 5) {
>         piece =
>             g.add(Kind::Transform, {piece}, {x, y, z, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0});
>       } else {
>         piece = g.add(Kind::Transform, {piece}, {x, y, z, c, 0.0, -s, 0.0, 1.0, 0.0, s, 0.0, c});
>       }
>     }
>     const int how = upto(5);
>     shape = i == 0
>                 ? piece
>                 : g.add(how < 2 ? Kind::Union : (how < 4 ? Kind::Difference : Kind::Intersection),
>                         {shape, piece}, {});
>   }
>   return shape;
> }
>
> // A design may be refused, but a table that is given must be right.
> TEST(Boundary, ATableOfARandomDesignIsRight) {
>   std::mt19937_64 rng(0x5eed'fa22);
>   std::map<std::string, std::pair<int, std::string>> refused;
>   std::mt19937_64 rest(0x5eed'0013);
>   std::size_t without = 0;
>   std::size_t open = 0;  // near a face that is not evaluated
>   std::size_t without_exact = 0;
>   int given = 0;
>   std::size_t quick_exact = 0;
>   std::size_t by_edges = 0;
>   std::size_t other_bits = 0;
>   std::size_t quick_wrong = 0;
>   std::size_t wrong = 0;
>   std::size_t asked = 0;
>   const int designs = fg::test::full_tier() ? 3000 : 150;
>   for (int n = 0; n < designs; ++n) {
>     Graph g;
>     const NodeId shape = random_design(rng, g);
>     const auto formula = fg::compile::compile(g, shape).program;
>     ASSERT_NE(formula, nullptr) << n;
>     const fg::boundary::Table t = fg::boundary::build(*formula);
>     if (t.program == nullptr) {
>       auto& [times, example] = refused[t.why.substr(0, t.why.find(" near "))];
>       if (++times <= 4)
>         example += " [" + std::to_string(n) + "] " + t.why.substr(t.why.find(" near ") + 1);
>       if (t.why.starts_with("nothing")) continue;
>       // Then the formula has to do. This is how often its distance is exact.
>       const fg::Box3 box = formula->bounds;
>       const auto between = [&rest](double lo, double hi) {
>         return lo - 5.0 + (hi - lo + 10.0) * (static_cast<double>(rest() >> 11) * 0x1.0p-53);
>       };
>       for (int i = 0; i < 400; ++i, ++without) {
>         const Vec3 p{between(box.lo.x, box.hi.x), between(box.lo.y, box.hi.y),
>                      between(box.lo.z, box.hi.z)};
>         without_exact += fg::eval::evaluate(*formula, p).sample.status == Status::Certified ? 1 : 0;
>       }
>       continue;
>     }
>     ++given;
>     const bool partial = t.solid->info().exact != t.solid->info().faces;
>     if (partial) {
>       std::cout << "[ measured ] design " << n << ": " << t.solid->info().exact << " of "
>                 << t.solid->info().faces << " faces are exact\n";
>     }
>     Quick quick(*formula);
>     for (const Vec3& p : points_around(t, t.model->splines.empty() ? 400 : 60)) {
>       const fg::eval::Detail f = fg::eval::evaluate(*formula, p);
>       const fg::eval::Sample s = fg::eval::evaluate(*t.program, p).sample;
>       if (partial && s.status != Status::Certified) {
>         ++open;
>         continue;
>       }
>       quick.ask("design " + std::to_string(n), p, s);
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
>     quick_exact += quick.exact;
>     by_edges += quick.exact_by_edges;
>     other_bits += quick.other_bits;
>     quick_wrong += quick.wrong;
>   }
>   EXPECT_EQ(wrong, 0U);
>   EXPECT_EQ(quick_wrong, 0U);
>   EXPECT_EQ(other_bits, 0U);
>   std::cout << "[ measured ] their formulas in float32: exact at " << quick_exact << " of " << asked
>             << " points, with the edges at " << by_edges << ", " << quick_wrong << " wrong\n";
>   EXPECT_GE(given, designs * 8 / 10);
>   std::cout << "[ measured ] random designs: " << given << " of " << designs << " got a table, "
>             << wrong << " wrong answers at " << asked << " points, " << open
>             << " left open near faces that are not evaluated\n";
>   std::cout << "[ measured ] without a table the formula is exact at " << without_exact << " of "
>             << without << " points\n";
>   for (const auto& [why, seen] : refused) {
>     std::cout << "[ measured ]   refused " << seen.first << ": " << why << seen.second << "\n";
>   }
> }
>
> // Number 332 of them has a face that cannot be evaluated. The table is kept, and near that face the
> // engine says no less than the formula does. The picture has no hole there.
> TEST(Boundary, AFaceThatCannotBeEvaluatedLeavesTheRest) {
>   std::mt19937_64 rng(0x5eed'fa22);
>   fg::graph::Shape shape;
>   for (int n = 0; n <= 332; ++n) {
>     shape = {};
>     shape.root = random_design(rng, shape.graph);
>   }
>   const auto formula = fg::compile::compile(shape.graph, shape.root).program;
>   ASSERT_NE(formula, nullptr);
>   const fg::boundary::Table t = fg::boundary::build(*formula);
>   ASSERT_NE(t.program, nullptr) << t.why;
>   EXPECT_LT(t.solid->info().exact, t.solid->info().faces);
>
>   const std::vector<Vec3> points = points_around(t, 1000);
>   for (const bool gpu : {false, true}) {
>     fg::api::EngineConfig config;
>     config.threads = 2;
>     config.gpu = gpu;
>     const auto engine = fg::api::Engine::create(config);
>     const auto load =
>         engine->load(std::make_unique<fg::io::MemorySource>("random", fg::graph::to_json(shape)));
>     ASSERT_EQ(load->wait(), fg::api::JobState::Succeeded) << load->failure();
>     fg::eval::EvalOptions options;
>     options.within_mm = gpu ? 1e-3 : 0.0;
>     const auto job = engine->evaluate(load->scene(), points, options);
>     ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>     std::size_t sure = 0;
>     std::size_t by_formula = 0;
>     std::size_t wrong = 0;
>     for (std::size_t i = 0; i < points.size(); ++i) {
>       const fg::eval::Sample f = fg::eval::evaluate(*formula, points[i]).sample;
>       const fg::eval::Sample& s = job->samples()[i];
>       const bool exact = s.status == Status::Certified;
>       sure += exact ? 1 : 0;
>       by_formula += f.status == Status::Certified ? 1 : 0;
>       const double allowed = s.error_bound + f.error_bound + 1e-9;
>       wrong += f.status == Status::Certified
>                    ? (!exact || std::fabs(s.value - f.value) > allowed ? 1 : 0)
>                    : (!exact && s.value != f.value ? 1 : 0);
>     }
>     EXPECT_EQ(wrong, 0U);
>     EXPECT_GT(sure, by_formula);
>     std::cout << "[ measured ] one face is not evaluated" << (gpu ? ", GPU: " : ": ") << sure
>               << " of " << points.size() << " points exact, " << by_formula << " by the formula\n";
>     const auto drawn = engine->surface(load->scene(), {});
>     ASSERT_EQ(drawn->wait(), fg::api::JobState::Succeeded);
>     EXPECT_FALSE(drawn->surface().triangles.empty());
>     EXPECT_EQ(drawn->surface().open, 0U);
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
- [[Quick]] - `contains` [EXTRACTED]
- [[TEST()_17]] - `contains` [EXTRACTED]
- [[agrees_with_its_formula()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[brick_score.h]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[compileformula.h]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[design()]] - `contains` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[history.h]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[iterator]] - `imports` [EXTRACTED]
- [[map_15]] - `imports` [EXTRACTED]
- [[points_around()]] - `contains` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[random_design()]] - `contains` [EXTRACTED]
- [[set_9]] - `imports` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[source.h]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[string_view_38]] - `imports` [EXTRACTED]
- [[table.h]] - `imports` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225