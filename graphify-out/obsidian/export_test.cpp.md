---
source_file: "tests/export_test.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# export_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/export_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/export_test.cpp) · 268 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// The export mesh and the creases (docs/specs/PHASE_1_5.md, step #12, marks 118 to 120, and step
// #10, mark 109): corners of cells with two records lie on the true edge, those with three on the
// true corner, records and not angles decide where an edge is, and the mesh is closed.
```

> [!abstract]- Full source (268 lines)
> ```cpp
> // The export mesh and the creases (docs/specs/PHASE_1_5.md, step #12, marks 118 to 120, and step
> // #10, mark 109): corners of cells with two records lie on the true edge, those with three on the
> // true corner, records and not angles decide where an edge is, and the mesh is closed.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <cstring>
> #include <iostream>
> #include <memory>
> #include <numbers>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/io/stl.h"
> #include "fieldgeom/mesh/export.h"
>
> namespace {
>
> using fg::Vec3;
> using fg::graph::Graph;
> using fg::graph::Kind;
> using fg::graph::NodeId;
> using fg::mesh::CreaseKind;
> using fg::mesh::ExportMesh;
>
> struct Part {
>   std::shared_ptr<const fg::compile::Program> program;
>   std::unique_ptr<fg::eval::Evaluator> evaluator;
>   ExportMesh mesh(double cell) const {
>     fg::mesh::ExportOptions how;
>     how.cell = cell;
>     return fg::mesh::export_mesh(*program, *evaluator, how, fg::null_job_context());
>   }
> };
>
> Part made(const Graph& g, NodeId root) {
>   Part p;
>   const fg::compile::Compiled c = fg::compile::compile(g, root);
>   EXPECT_NE(c.program, nullptr);
>   p.program = c.program;
>   if (p.program != nullptr) p.evaluator = fg::eval::make_reference_evaluator(p.program);
>   return p;
> }
>
> // How far q is from the nearest edge of a box with half sizes h about c, and from its nearest
> // corner.
> double to_box_edge(const Vec3& q, const Vec3& c, const Vec3& h) {
>   const double d[3] = {std::abs(q.x - c.x) - h.x, std::abs(q.y - c.y) - h.y,
>                        std::abs(q.z - c.z) - h.z};
>   double best = 1e300;
>   for (int along = 0; along < 3; ++along) {
>     const int u = (along + 1) % 3;
>     const int v = (along + 2) % 3;
>     const double past = std::max(d[along], 0.0);
>     best = std::min(best, std::sqrt(d[u] * d[u] + d[v] * d[v] + past * past));
>   }
>   return best;
> }
> double to_box_corner(const Vec3& q, const Vec3& c, const Vec3& h) {
>   const double d[3] = {std::abs(q.x - c.x) - h.x, std::abs(q.y - c.y) - h.y,
>                        std::abs(q.z - c.z) - h.z};
>   return std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
> }
>
> // Mark 118, between planes.
> TEST(ExportMesh, TheCornersOfABoxLieOnItsEdgesAndCorners) {
>   Graph g;
>   const NodeId box = g.add(Kind::Box, {}, {20.0, 16.0, 12.0});
>   const Vec3 c{0.37, 0.21, 0.13};
>   const Part part = made(g, g.add(Kind::Transform, {box}, {c.x, c.y, c.z}));
>   const ExportMesh m = part.mesh(1.0);
>   ASSERT_TRUE(m.note.empty()) << m.note;
>   ASSERT_FALSE(m.triangles.empty());
>   const Vec3 h{10.0, 8.0, 6.0};
>   double worst_edge = 0.0;
>   double worst_corner = 0.0;
>   for (std::size_t i = 0; i < m.points.size(); ++i) {
>     if (m.meets[i] == 2) worst_edge = std::max(worst_edge, to_box_edge(m.points[i], c, h));
>     if (m.meets[i] >= 3) worst_corner = std::max(worst_corner, to_box_corner(m.points[i], c, h));
>   }
>   EXPECT_LE(worst_edge, 1e-9);
>   EXPECT_LE(worst_corner, 1e-9);
>   EXPECT_EQ(m.on_corners, 8U);
>   EXPECT_GT(m.on_edges, 100U);
>   EXPECT_EQ(m.not_refined, 0U);
>   EXPECT_EQ(m.thin, 0U);
>   EXPECT_EQ(fg::mesh::open_sides(m), 0U);
>   EXPECT_EQ(m.records.size() * 3, m.triangles.size());
>   std::cout << "[ measured ] box: " << m.on_edges << " corners on edges, farthest " << worst_edge
>             << " mm; 8 on corners, farthest " << worst_corner << " mm\n";
>
>   // Mark 109, convex: the twelve edges of a box, each at 90 degrees.
>   const fg::mesh::Creases creases = fg::mesh::creases(*part.program, *part.evaluator, m);
>   EXPECT_EQ(creases.edges.size(), 12U);
>   for (const fg::mesh::Crease& e : creases.edges) {
>     EXPECT_EQ(e.kind, CreaseKind::Convex);
>     EXPECT_NEAR(e.least_angle, 90.0, 1e-9);
>     EXPECT_NEAR(e.most_angle, 90.0, 1e-9);
>   }
> }
>
> // Mark 118, between a plane and a cylinder, and mark 120.
> TEST(ExportMesh, TheRimOfAHoleLiesOnItsCircleAndTheFileReadsBack) {
>   Graph g;
>   const NodeId plate = g.add(Kind::Box, {}, {60.0, 40.0, 6.0});
>   const NodeId drill = g.add(Kind::Cylinder, {}, {10.0, 20.0});
>   const NodeId placed = g.add(Kind::Transform, {drill}, {3.3, 1.7, 0.0});
>   const NodeId cut = g.add(Kind::Difference, {plate, placed}, {});
>   const Vec3 c{0.11, 0.23, 0.31};
>   const Part part = made(g, g.add(Kind::Transform, {cut}, {c.x, c.y, c.z}));
>   const ExportMesh m = part.mesh(0.75);
>   ASSERT_TRUE(m.note.empty()) << m.note;
>   double worst_rim = 0.0;
>   double worst_edge = 0.0;
>   std::size_t rim = 0;
>   for (std::size_t i = 0; i < m.points.size(); ++i) {
>     if (m.meets[i] != 2) continue;
>     const Vec3 q = m.points[i] - c;
>     const double from_axis = std::sqrt((q.x - 3.3) * (q.x - 3.3) + (q.y - 1.7) * (q.y - 1.7));
>     if (from_axis < 7.0) {
>       const double off = std::sqrt((from_axis - 5.0) * (from_axis - 5.0) +
>                                    (std::abs(q.z) - 3.0) * (std::abs(q.z) - 3.0));
>       worst_rim = std::max(worst_rim, off);
>       ++rim;
>     } else {
>       worst_edge = std::max(worst_edge, to_box_edge(m.points[i], c, {30.0, 20.0, 3.0}));
>     }
>   }
>   EXPECT_GT(rim, 40U);
>   EXPECT_LE(worst_rim, 1e-6);
>   EXPECT_LE(worst_edge, 1e-9);
>   EXPECT_EQ(fg::mesh::open_sides(m), 0U);
>   std::cout << "[ measured ] plate with a hole: " << rim << " corners on the rims, farthest "
>             << worst_rim << " mm\n";
>
>   // Mark 109: the rim of a hole is a convex edge of 90 degrees, all the way round.
>   const fg::mesh::Creases creases = fg::mesh::creases(*part.program, *part.evaluator, m);
>   for (const fg::mesh::Crease& e : creases.edges) {
>     EXPECT_EQ(e.kind, CreaseKind::Convex);
>     EXPECT_NEAR(e.least_angle, 90.0, 1e-6);
>     EXPECT_NEAR(e.most_angle, 90.0, 1e-6);
>   }
>
>   // The file: as many triangles, the same corners as far as an STL holds them, a record each.
>   const std::string bytes = fg::mesh::stl_bytes(m);
>   fg::io::TriangleMesh back;
>   std::string why;
>   ASSERT_TRUE(fg::io::read_stl(bytes, back, why)) << why;
>   ASSERT_EQ(back.triangles.size(), m.triangles.size());
>   double moved = 0.0;
>   for (std::size_t t = 0; t < m.triangles.size(); ++t) {
>     moved = std::max(moved, norm(back.points[back.triangles[t]] - m.points[m.triangles[t]]));
>   }
>   EXPECT_LE(moved, 1e-5) << "an STL holds single precision";
>   const std::string records = fg::mesh::records_text(m);
>   EXPECT_EQ(records.size(), m.records.size() * 17);
>   for (const fg::PatchId& r : m.records) EXPECT_FALSE(r.none());
> }
>
> // Marks 109 and 119: a pocket with sharp walls has concave edges of 90 degrees, and a crease of
> // 5 degrees between two records stays an edge.
> TEST(ExportMesh, ConcaveEdgesAreConcaveAndFiveDegreesStaySharp) {
>   {
>     Graph g;
>     const NodeId block = g.add(Kind::Box, {}, {40.0, 30.0, 20.0});
>     const NodeId pocket = g.add(Kind::Box, {}, {20.0, 12.0, 14.0});  // it reaches above the block
>     const NodeId placed = g.add(Kind::Transform, {pocket}, {1.3, 0.7, 5.0});
>     const NodeId cut = g.add(Kind::Difference, {block, placed}, {});
>     const Part part = made(g, g.add(Kind::Transform, {cut}, {0.17, 0.29, 0.41}));
>     const ExportMesh m = part.mesh(1.0);
>     ASSERT_TRUE(m.note.empty()) << m.note;
>     EXPECT_EQ(fg::mesh::open_sides(m), 0U);
>     const fg::mesh::Creases creases = fg::mesh::creases(*part.program, *part.evaluator, m);
>     int concave = 0;
>     int convex = 0;
>     for (const fg::mesh::Crease& e : creases.edges) {
>       EXPECT_NE(e.kind, CreaseKind::Mixed);
>       EXPECT_NE(e.kind, CreaseKind::Smooth);
>       EXPECT_NEAR(e.least_angle, 90.0, 1e-9);
>       EXPECT_NEAR(e.most_angle, 90.0, 1e-9);
>       concave += e.kind == CreaseKind::Concave ? 1 : 0;
>       convex += e.kind == CreaseKind::Convex ? 1 : 0;
>     }
>     // The pocket: four edges up its corners and four round its floor are concave. Its four rim
>     // edges and the twelve of the block are convex.
>     EXPECT_EQ(concave, 8);
>     EXPECT_EQ(convex, 16);
>   }
>   {
>     // A block whose top is two planes that meet at 5 degrees along the line x = 0, z = 5,
>     // moved off the grid by (0.17, 0.29, 0.41).
>     const double tilt = 5.0 * std::numbers::pi / 180.0;
>     Graph g;
>     const NodeId block = g.add(Kind::Box, {}, {40.0, 30.0, 20.0});
>     const NodeId flat = g.add(Kind::Plane, {}, {0.0, 0.0, 1.0, 5.0});
>     const NodeId sloped =
>         g.add(Kind::Plane, {}, {std::sin(tilt), 0.0, std::cos(tilt), 5.0 * std::cos(tilt)});
>     const NodeId cut = g.add(Kind::Intersection, {block, flat, sloped}, {});
>     const Part part = made(g, g.add(Kind::Transform, {cut}, {0.17, 0.29, 0.41}));
>     const ExportMesh m = part.mesh(0.9);
>     ASSERT_TRUE(m.note.empty()) << m.note;
>     EXPECT_EQ(fg::mesh::open_sides(m), 0U);
>     const fg::mesh::Creases creases = fg::mesh::creases(*part.program, *part.evaluator, m);
>     int found = 0;
>     for (const fg::mesh::CreasePoint& c : creases.points) {
>       if (std::abs(c.angle - 5.0) > 1e-6) continue;
>       ++found;
>       EXPECT_EQ(c.kind, CreaseKind::Convex);
>       EXPECT_NEAR(c.angle, 5.0, 1e-9);
>       EXPECT_NEAR(c.point.x, 0.17, 1e-9);
>       EXPECT_NEAR(c.point.z, 5.41, 1e-9);
>       EXPECT_NEAR(std::abs(c.along.y), 1.0, 1e-9);
>     }
>     EXPECT_GT(found, 20) << "the crease of 5 degrees is an edge of the mesh";
>   }
> }
>
> // Mark 119: one record, no edge, however tightly the face turns. And two faces of one piece that
> // an offset rounds into each other are smooth.
> TEST(ExportMesh, ATightRoundOfOneRecordGetsNoEdge) {
>   {
>     Graph g;
>     const NodeId rod = g.add(Kind::Capsule, {}, {1.6, 12.0});
>     const Part part = made(g, g.add(Kind::Transform, {rod}, {0.21, 0.33, 0.47}));
>     const ExportMesh m = part.mesh(1.0);
>     ASSERT_TRUE(m.note.empty()) << m.note;
>     const fg::mesh::Creases creases = fg::mesh::creases(*part.program, *part.evaluator, m);
>     for (const fg::mesh::Crease& e : creases.edges) {
>       EXPECT_EQ(e.kind, CreaseKind::Smooth) << "a capsule's wall runs smoothly into its ends";
>     }
>     EXPECT_EQ(fg::mesh::open_sides(m), 0U);
>   }
>   {
>     Graph g;
>     const NodeId ball = g.add(Kind::Sphere, {}, {1.7});
>     const Part part = made(g, g.add(Kind::Transform, {ball}, {0.21, 0.33, 0.47}));
>     const ExportMesh m = part.mesh(1.0);
>     ASSERT_TRUE(m.note.empty()) << m.note;
>     EXPECT_TRUE(m.edges.empty());
>     EXPECT_EQ(m.on_edges + m.on_corners, 0U);
>   }
>   {
>     // A box grown by 2: its edges are rounds of radius 2, and no corner of a cell may be pulled
>     // off them onto the sharp edge that the box's own planes would make.
>     Graph g;
>     const NodeId box = g.add(Kind::Box, {}, {20.0, 16.0, 12.0});
>     const NodeId grown = g.add(Kind::Offset, {box}, {2.0});
>     const Part part = made(g, g.add(Kind::Transform, {grown}, {0.21, 0.33, 0.47}));
>     const ExportMesh m = part.mesh(1.0);
>     ASSERT_TRUE(m.note.empty()) << m.note;
>     std::vector<fg::eval::Sample> at(m.points.size());
>     part.evaluator->eval(m.points, fg::eval::EvalOptions{}, at);
>     double worst = 0.0;
>     for (const fg::eval::Sample& s : at) worst = std::max(worst, std::abs(s.value));
>     EXPECT_LE(worst, 1e-5) << "every corner of the mesh is on the grown surface";
>     const fg::mesh::Creases creases = fg::mesh::creases(*part.program, *part.evaluator, m);
>     for (const fg::mesh::Crease& e : creases.edges) {
>       EXPECT_EQ(e.kind, CreaseKind::Smooth);
>     }
>   }
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Memory_5]] - `imports` [EXTRACTED]
- [[Numbers_2]] - `imports` [EXTRACTED]
- [[Part_6]] - `contains` [EXTRACTED]
- [[TEST()_22]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[export.h]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[made()_2]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[stl.h]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[to_box_corner()]] - `contains` [EXTRACTED]
- [[to_box_edge()]] - `contains` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185