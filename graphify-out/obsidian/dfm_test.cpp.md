---
source_file: "tests/dfm_test.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# dfm_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/dfm_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/dfm_test.cpp) · 278 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Relations between bodies and the questions a milled part is judged by
// (docs/specs/PHASE_1_5.md, step #11, marks 112 to 116).
```

> [!abstract]- Full source (278 lines)
> ```cpp
> // Relations between bodies and the questions a milled part is judged by
> // (docs/specs/PHASE_1_5.md, step #11, marks 112 to 116).
> #include <gtest/gtest.h>
>
> #include <cmath>
> #include <iostream>
> #include <memory>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/dfm/dfm.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/mesh/export.h"
> #include "fieldgeom/view/witness.h"
>
> namespace {
>
> using fg::Vec3;
> using fg::dfm::Body;
> using fg::dfm::Relation;
> using fg::graph::Graph;
> using fg::graph::Kind;
> using fg::graph::NodeId;
>
> struct Part {
>   std::shared_ptr<const fg::compile::Program> program;
>   std::unique_ptr<fg::eval::Evaluator> evaluator;
>   Body body() const { return {program.get(), evaluator.get()}; }
>   std::vector<fg::view::Witness> points(double spacing) const {
>     fg::view::WitnessOptions how;
>     how.pieces = false;  // places to measure at, as the checks ask for them
>     how.spacing = spacing;
>     fg::view::WitnessCache cache =
>         fg::view::witnesses(*program, *evaluator, how, fg::null_job_context());
>     EXPECT_TRUE(cache.note.empty()) << cache.note;
>     return std::move(cache.points);
>   }
>   fg::mesh::Creases creases(double cell) const {
>     fg::mesh::ExportOptions how;
>     how.cell = cell;
>     const fg::mesh::ExportMesh m =
>         fg::mesh::export_mesh(*program, *evaluator, how, fg::null_job_context());
>     EXPECT_TRUE(m.note.empty()) << m.note;
>     return fg::mesh::creases(*program, *evaluator, m);
>   }
> };
> Part made(const Graph& g, NodeId root) {
>   Part p;
>   const fg::compile::Compiled c = fg::compile::compile(g, root);
>   EXPECT_NE(c.program, nullptr);
>   p.program = c.program;
>   if (p.program != nullptr) p.evaluator = fg::eval::make_reference_evaluator(p.program);
>   return p;
> }
> Part box_at(double x, double y, double z, const Vec3& at) {
>   Graph g;
>   const NodeId box = g.add(Kind::Box, {}, {x, y, z});
>   return made(g, g.add(Kind::Transform, {box}, {at.x, at.y, at.z}));
> }
>
> fg::dfm::Clearance between(const Part& a, const Part& b, double tolerance) {
>   fg::dfm::ClearanceOptions how;
>   how.tolerance = tolerance;
>   return fg::dfm::clearance(a.body(), b.body(), how, fg::null_job_context());
> }
>
> // Mark 112.
> TEST(Dfm, TheClearanceIntervalHoldsTheGapAndIsAsNarrowAsAsked) {
>   const auto check = [](const fg::dfm::Clearance& c, double gap, double tolerance,
>                         const char* what) {
>     EXPECT_EQ(c.relation, Relation::Apart) << what << ": " << c.note;
>     EXPECT_LE(c.least, gap) << what;
>     EXPECT_GE(c.most, gap * (1.0 - 1e-12)) << what;
>     EXPECT_LE(c.most - c.least, tolerance) << what;
>     EXPECT_TRUE(c.reached) << what;
>     EXPECT_LE(norm(c.on_a - c.on_b), c.most + 1e-12) << what;
>     std::cout << "[ measured ] " << what << ": gap " << gap << " in [" << c.least << ", " << c.most
>               << "], " << c.asked << " points asked\n";
>   };
>   {
>     // A block held 0.75 mm above a plate: two flat faces of 10 x 10 mm that face each other.
>     const Part plate = box_at(30.0, 30.0, 4.0, {0.0, 0.0, 0.0});
>     const Part block = box_at(10.0, 10.0, 10.0, {3.0, 2.0, 7.75});
>     check(between(plate, block, 0.05), 0.75, 0.05, "plate and block");
>   }
>   {
>     Graph g;
>     const Part one = made(g, g.add(Kind::Sphere, {}, {10.0}));
>     Graph h;
>     const NodeId ball = h.add(Kind::Sphere, {}, {6.0});
>     const Part other = made(h, h.add(Kind::Transform, {ball}, {10.0, 0.0, 0.0}));
>     check(between(one, other, 1e-3), 2.0, 1e-3, "two spheres");
>   }
>   {
>     // A pin of radius 5 inside a ring whose hole has a radius of 14: 9 mm all the way round.
>     Graph g;
>     const Part pin = made(g, g.add(Kind::Cylinder, {}, {10.0, 30.0}));
>     Graph h;
>     const Part ring = made(h, h.add(Kind::Torus, {}, {40.0, 12.0}));
>     check(between(pin, ring, 0.02), 9.0, 0.02, "a turned pair");
>   }
> }
>
> // Mark 113.
> TEST(Dfm, BodiesThatCutEachOtherAreNamedAndBodiesThatTouchGetABound) {
>   {
>     const Part a = box_at(20.0, 20.0, 20.0, {0.0, 0.0, 0.0});
>     const Part b = box_at(20.0, 20.0, 20.0, {15.0, 3.0, 2.0});
>     const fg::dfm::Clearance c = between(a, b, 0.01);
>     ASSERT_EQ(c.relation, Relation::Cutting);
>     const fg::eval::Detail in_a = fg::eval::evaluate(*a.program, c.inside_both);
>     const fg::eval::Detail in_b = fg::eval::evaluate(*b.program, c.inside_both);
>     EXPECT_LT(in_a.sample.value, -in_a.sample.error_bound);
>     EXPECT_LT(in_b.sample.value, -in_b.sample.error_bound);
>   }
>   {
>     // A block standing on a plate: the gap is 0, and no number is certified for it.
>     const Part plate = box_at(30.0, 30.0, 4.0, {0.0, 0.0, 0.0});
>     const Part block = box_at(10.0, 10.0, 10.0, {3.0, 2.0, 7.0});
>     const fg::dfm::Clearance c = between(plate, block, 0.05);
>     EXPECT_EQ(c.relation, Relation::Touching) << c.note;
>     EXPECT_EQ(c.least, 0.0);
>     EXPECT_LE(c.most, 0.05);
>     EXPECT_STREQ(to_string(c.relation), "touching");
>   }
> }
>
> // A block of 40 x 30 x 20 with a pocket that leaves walls of 2 mm and a floor of 1.5 mm.
> Part tray() {
>   Graph g;
>   const NodeId block = g.add(Kind::Box, {}, {40.0, 30.0, 20.0});
>   const NodeId pocket = g.add(Kind::Box, {}, {36.0, 26.0, 20.5});
>   const NodeId placed = g.add(Kind::Transform, {pocket}, {0.0, 0.0, 1.75});
>   return made(g, g.add(Kind::Difference, {block, placed}, {}));
> }
>
> // Mark 114.
> TEST(Dfm, TheWallAndTheFloorOfATrayAreAsThickAsTheyWereMade) {
>   const Part part = tray();
>   const fg::dfm::Wall wall = fg::dfm::wall_at(part.body(), {20.0, 3.0, 2.0}, 50.0);
>   ASSERT_TRUE(wall.found) << wall.why;
>   EXPECT_NEAR(wall.thickness, 2.0, wall.bound + 1e-12);
>   EXPECT_LE(wall.bound, 1e-6);
>   EXPECT_NE(wall.face.bits, wall.opposite.bits);
>   const fg::dfm::Wall floor = fg::dfm::wall_at(part.body(), {1.0, 2.0, -10.0}, 50.0);
>   ASSERT_TRUE(floor.found) << floor.why;
>   EXPECT_NEAR(floor.thickness, 1.5, floor.bound + 1e-12);
>   EXPECT_LE(floor.bound, 1e-6);
>   const fg::dfm::Wall far = fg::dfm::wall_at(part.body(), {1.0, 2.0, -10.0}, 1.0);
>   EXPECT_FALSE(far.found);
>
>   const std::vector<fg::view::Witness> points = part.points(1.0);
>   const fg::dfm::Walls thin = fg::dfm::thin_walls(part.body(), points, 2.5, fg::null_job_context());
>   ASSERT_TRUE(thin.note.empty()) << thin.note;
>   // Ten faces have a thin place behind them: the four sides outside and inside, the bottom and
>   // the floor.
>   EXPECT_EQ(thin.thin.size(), 10U);
>   int floors = 0;
>   int walls = 0;
>   for (const fg::dfm::ThinWall& w : thin.thin) {
>     const bool is_floor = std::abs(w.least - 1.5) <= 1e-3;
>     const bool is_wall = std::abs(w.least - 2.0) <= 1e-3;
>     EXPECT_TRUE(is_floor || is_wall) << w.least;
>     floors += is_floor ? 1 : 0;
>     walls += is_wall ? 1 : 0;
>   }
>   EXPECT_EQ(floors, 2);
>   EXPECT_EQ(walls, 8);
>   ASSERT_FALSE(thin.thin.empty());
>   EXPECT_NEAR(thin.thin.front().least, 1.5, 1e-3) << "thinnest first";
> }
>
> // Mark 115.
> TEST(Dfm, AToolFitsARoundCornerOfItsRadiusOrMoreAndNoSharpOneAlongIt) {
>   const Vec3 up{0.0, 0.0, 1.0};
>   {
>     // A pocket of 24 x 16 with corners rounded at 3 mm, 12 deep, open at the top.
>     Graph g;
>     const NodeId block = g.add(Kind::Box, {}, {40.0, 30.0, 20.0});
>     const NodeId long_way = g.add(Kind::Box, {}, {24.0, 10.0, 14.0});
>     const NodeId short_way = g.add(Kind::Box, {}, {18.0, 16.0, 14.0});
>     std::vector<NodeId> pieces{long_way, short_way};
>     for (const double x : {-9.0, 9.0}) {
>       for (const double y : {-5.0, 5.0}) {
>         const NodeId round = g.add(Kind::Cylinder, {}, {6.0, 14.0});
>         pieces.push_back(g.add(Kind::Transform, {round}, {x, y, 0.0}));
>       }
>     }
>     const NodeId pocket = g.add(Kind::Union, pieces, {});
>     const NodeId placed = g.add(Kind::Transform, {pocket}, {0.3, 0.2, 5.0});
>     const Part part = made(g, g.add(Kind::Difference, {block, placed}, {}));
>     const fg::mesh::Creases creases = part.creases(0.9);
>     const std::vector<fg::view::Witness> points = part.points(0.9);
>     const fg::dfm::Corners small = fg::dfm::corners(part.body(), creases, points, 2.5, up);
>     EXPECT_EQ(small.refused, 0U);
>     EXPECT_EQ(small.corners.size(), 4U);
>     const fg::dfm::Corners large = fg::dfm::corners(part.body(), creases, points, 4.0, up);
>     EXPECT_EQ(large.refused, 4U);
>     ASSERT_EQ(large.corners.size(), 4U);
>     for (const fg::dfm::Corner& c : large.corners) {
>       EXPECT_FALSE(c.sharp);
>       EXPECT_FALSE(c.fits);
>       EXPECT_NEAR(c.radius, 3.0, 1e-9);
>     }
>     const fg::dfm::Corners exact = fg::dfm::corners(part.body(), creases, points, 3.0, up);
>     EXPECT_EQ(exact.refused, 0U) << "a tool of the corner's own radius fits";
>   }
>   {
>     // The same pocket with sharp corners: no tool gets into them. The edge of its floor is
>     // square to the tool and is not a corner for it.
>     Graph g;
>     const NodeId block = g.add(Kind::Box, {}, {40.0, 30.0, 20.0});
>     const NodeId pocket = g.add(Kind::Box, {}, {24.0, 16.0, 14.0});
>     const NodeId placed = g.add(Kind::Transform, {pocket}, {0.3, 0.2, 5.0});
>     const Part part = made(g, g.add(Kind::Difference, {block, placed}, {}));
>     const fg::mesh::Creases creases = part.creases(0.9);
>     const std::vector<fg::view::Witness> points = part.points(0.9);
>     for (const double radius : {0.1, 2.5, 4.0}) {
>       const fg::dfm::Corners c = fg::dfm::corners(part.body(), creases, points, radius, up);
>       EXPECT_EQ(c.corners.size(), 4U) << radius;
>       EXPECT_EQ(c.refused, 4U) << radius;
>       for (const fg::dfm::Corner& k : c.corners) {
>         EXPECT_TRUE(k.sharp);
>         EXPECT_EQ(k.radius, 0.0);
>       }
>     }
>   }
> }
>
> // Mark 116.
> TEST(Dfm, AnUndercutIsNotReachedFromAboveAndIsReachedFromTheSide) {
>   // A block with a slot cut into its side: 10 deep from x = 20, 6 high, all the way along y.
>   Graph g;
>   const NodeId block = g.add(Kind::Box, {}, {40.0, 30.0, 20.0});
>   const NodeId slot = g.add(Kind::Box, {}, {20.0, 40.0, 6.0}, "slot");
>   const NodeId placed = g.add(Kind::Transform, {slot}, {20.0, 0.0, 0.0});
>   const Part part = made(g, g.add(Kind::Difference, {block, placed}, {}));
>   const std::vector<fg::view::Witness> points = part.points(1.0);
>   const fg::dfm::ReachOptions how;
>   const fg::dfm::Reach above =
>       fg::dfm::reach(part.body(), Body{}, points, {0.0, 0.0, 1.0}, how, fg::null_job_context());
>   ASSERT_TRUE(above.note.empty()) << above.note;
>   EXPECT_EQ(above.rays, points.size());
>   int of_slot = 0;
>   for (const fg::dfm::FaceReach& f : above.faces) {
>     if (f.face.node() == slot.v) {
>       ++of_slot;
>       EXPECT_EQ(f.reached, 0U) << "face " << f.face.face() << " of the slot, from above";
>     } else if (f.face.face() == 5) {
>       EXPECT_EQ(f.reached, f.points) << "the top of the block";
>     } else if (f.face.face() == 4) {
>       EXPECT_EQ(f.reached, 0U) << "the bottom of the block";
>     }
>   }
>   EXPECT_EQ(of_slot, 3) << "the slot shows its floor, its roof and its back";
>   EXPECT_EQ(above.unreached, 4U);
>
>   const fg::dfm::Reach side =
>       fg::dfm::reach(part.body(), Body{}, points, {1.0, 0.0, 0.0}, how, fg::null_job_context());
>   for (const fg::dfm::FaceReach& f : side.faces) {
>     if (f.face.node() == slot.v) {
>       EXPECT_GE(f.share(), 0.9) << "face " << f.face.face() << " of the slot, from the side";
>     }
>   }
>
>   // A fixture in the way: a plate over the whole part hides its top from above.
>   const Part lid = box_at(60.0, 50.0, 4.0, {0.0, 0.0, 20.0});
>   const fg::dfm::Reach under =
>       fg::dfm::reach(part.body(), lid.body(), points, {0.0, 0.0, 1.0}, how, fg::null_job_context());
>   for (const fg::dfm::FaceReach& f : under.faces) EXPECT_EQ(f.reached, 0U);
>   std::cout << "[ measured ] reach: " << points.size() << " points, " << above.rays
>             << " lines from above, " << above.asked << " points asked\n";
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Memory_5]] - `imports` [EXTRACTED]
- [[Part_4]] - `contains` [EXTRACTED]
- [[TEST()_27]] - `contains` [EXTRACTED]
- [[between()_1]] - `contains` [EXTRACTED]
- [[box_at()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[dfm.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[export.h]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[made()]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[tray()]] - `contains` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]
- [[witness.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185