---
source_file: "tests/scan_test.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# scan_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/scan_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scan_test.cpp) · 200 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// A scan against a part, both ways (docs/specs/PHASE_1_5.md, step #9, marks 103 to 105): the
// read-out keeps certified deviations apart from lower bounds and from unknowns, and the pass
// from the part to the scan finds a boss that is missing and a region that was not scanned.
```

> [!abstract]- Full source (200 lines)
> ```cpp
> // A scan against a part, both ways (docs/specs/PHASE_1_5.md, step #9, marks 103 to 105): the
> // read-out keeps certified deviations apart from lower bounds and from unknowns, and the pass
> // from the part to the scan finds a boss that is missing and a region that was not scanned.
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
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/io/stl.h"
> #include "fieldgeom/mesh/export.h"
> #include "fieldgeom/scan/compare.h"
> #include "fieldgeom/view/witness.h"
>
> namespace {
>
> using fg::Vec3;
> using fg::graph::Graph;
> using fg::graph::Kind;
> using fg::graph::NodeId;
>
> struct Part {
>   std::shared_ptr<const fg::compile::Program> program;
>   std::unique_ptr<fg::eval::Evaluator> evaluator;
> };
> Part made(const Graph& g, NodeId root) {
>   Part p;
>   const fg::compile::Compiled c = fg::compile::compile(g, root);
>   EXPECT_NE(c.program, nullptr);
>   p.program = c.program;
>   if (p.program != nullptr) p.evaluator = fg::eval::make_reference_evaluator(p.program);
>   return p;
> }
>
> // The triangles of a shape, as a scan of it would give them.
> fg::io::TriangleMesh scan_of(const Part& part, double cell) {
>   fg::mesh::ExportOptions how;
>   how.cell = cell;
>   const fg::mesh::ExportMesh m =
>       fg::mesh::export_mesh(*part.program, *part.evaluator, how, fg::null_job_context());
>   EXPECT_TRUE(m.note.empty()) << m.note;
>   return {m.points, m.triangles};
> }
>
> // Points on every face of a part, each with its record.
> void points_of(const Part& part, double spacing, std::vector<Vec3>& points,
>                std::vector<fg::PatchId>& faces) {
>   fg::view::WitnessOptions how;
>   how.pieces = false;  // as the engine asks for them when it compares a scan
>   how.spacing = spacing;
>   const fg::view::WitnessCache cache =
>       fg::view::witnesses(*part.program, *part.evaluator, how, fg::null_job_context());
>   EXPECT_TRUE(cache.note.empty()) << cache.note;
>   for (const fg::view::Witness& w : cache.points) {
>     points.push_back(w.point);
>     faces.push_back(w.patch);
>   }
> }
>
> // Mark 103.
> TEST(Scan, TheReadOutKeepsTheThreeKindsOfAnswerApart) {
>   using fg::eval::Sample;
>   using fg::eval::Status;
>   const auto sample = [](double value, double bound, Status status) {
>     Sample s;
>     s.value = value;
>     s.error_bound = bound;
>     s.status = status;
>     return s;
>   };
>   const std::vector<Sample> samples = {
>       sample(0.10, 1e-9, Status::Certified), sample(-0.10, 1e-9, Status::Certified),
>       sample(0.02, 2e-9, Status::Certified), sample(7.0, 0.5, Status::BoundOnly),
>       sample(-3.0, 0.5, Status::BoundOnly),  sample(50.0, 0.0, Status::Unknown),
>   };
>   const fg::scan::ReadOut r = fg::scan::read_out(samples);
>   EXPECT_EQ(r.samples, 6U);
>   EXPECT_EQ(r.certified, 3U);
>   EXPECT_EQ(r.bound_only, 2U);
>   EXPECT_EQ(r.unknown, 1U);
>   EXPECT_EQ(r.certified + r.bound_only + r.unknown, r.samples);
>   // Nothing of the larger numbers, which are bounds and an unknown, is in the certified ones.
>   EXPECT_EQ(r.most_out, 0.10);
>   EXPECT_EQ(r.most_in, -0.10);
>   EXPECT_NEAR(r.mean_size, (0.10 + 0.10 + 0.02) / 3.0, 1e-15);
>   EXPECT_EQ(r.widest_bound, 2e-9);
>   ASSERT_NE(r.worst, fg::scan::kNone);
>   EXPECT_EQ(std::abs(samples[r.worst].value), 0.10);
>   EXPECT_EQ(r.farthest, 3U);
>   EXPECT_EQ(r.at_least, 6.5);
>
>   // The box with steps of +0.1 and -0.1 mm on its top (mark 47), asked of the field itself.
>   Graph g;
>   const Part box = made(g, g.add(Kind::Box, {}, {40.0, 30.0, 12.0}));
>   std::vector<Vec3> scan;
>   for (int i = -18; i <= 18; ++i) {
>     for (int j = -13; j <= 13; ++j) scan.push_back({1.0 * i, 1.0 * j, i < 0 ? 6.1 : 5.9});
>   }
>   std::vector<Sample> at(scan.size());
>   box.evaluator->eval(scan, fg::eval::EvalOptions{}, at);
>   const fg::scan::ReadOut steps = fg::scan::read_out(at);
>   EXPECT_EQ(steps.certified, steps.samples);
>   EXPECT_NEAR(steps.most_out, 0.1, 1e-12);
>   EXPECT_NEAR(steps.most_in, -0.1, 1e-12);
> }
>
> // Mark 104.
> TEST(Scan, AMissingBossIsFlaggedAtNoCoverage) {
>   Graph g;
>   const NodeId plate = g.add(Kind::Box, {}, {60.0, 40.0, 6.0});
>   const NodeId pin = g.add(Kind::Cylinder, {}, {12.0, 10.0}, "boss");
>   const NodeId stood = g.add(Kind::Transform, {pin}, {10.3, 4.2, 8.0});
>   const Part whole = made(g, g.add(Kind::Union, {plate, stood}, {}));
>   const Part without = made(g, plate);
>   const fg::io::TriangleMesh scan = scan_of(without, 0.8);
>   std::vector<Vec3> points;
>   std::vector<fg::PatchId> faces;
>   points_of(whole, 1.0, points, faces);
>   const fg::scan::Coverage c = fg::scan::coverage(points, faces, scan, 0.05);
>   ASSERT_TRUE(c.note.empty()) << c.note;
>   int of_boss = 0;
>   for (const fg::scan::FaceCover& f : c.faces) {
>     if (f.face.node() == pin.v) {
>       ++of_boss;
>       EXPECT_EQ(f.covered, 0U);
>       EXPECT_TRUE(f.flagged());
>     } else {
>       EXPECT_GE(f.share(), 0.99) << "face " << f.face.face() << " of the plate";
>       EXPECT_FALSE(f.flagged());
>     }
>   }
>   EXPECT_EQ(of_boss, 2) << "the side of the boss and its top";
>   EXPECT_EQ(c.flagged, 2U);
>   std::cout << "[ measured ] missing boss: " << c.points << " points on " << c.faces.size()
>             << " faces, " << c.flagged << " faces at 0%\n";
> }
>
> // Mark 105.
> TEST(Scan, ARegionThatWasNotScannedShowsAsFacesWithoutCoverage) {
>   Graph g;
>   const Part plate = made(g, g.add(Kind::Box, {}, {60.0, 40.0, 6.0}));
>   fg::io::TriangleMesh scan = scan_of(plate, 0.8);
>   // The scanner did not see anything beyond x = 0.
>   std::vector<std::uint32_t> seen;
>   for (std::size_t t = 0; t + 2 < scan.triangles.size(); t += 3) {
>     bool hidden = false;
>     for (int k = 0; k < 3; ++k) hidden = hidden || scan.points[scan.triangles[t + k]].x > 0.0;
>     if (!hidden)
>       seen.insert(seen.end(), scan.triangles.begin() + t, scan.triangles.begin() + t + 3);
>   }
>   scan.triangles = seen;
>   std::vector<Vec3> points;
>   std::vector<fg::PatchId> faces;
>   points_of(plate, 1.0, points, faces);
>   const fg::scan::Coverage c = fg::scan::coverage(points, faces, scan, 0.05);
>   ASSERT_EQ(c.faces.size(), 6U);
>   for (const fg::scan::FaceCover& f : c.faces) {
>     // The faces of a box in the order x-, x+, y-, y+, z-, z+.
>     const std::uint32_t face = f.face.face();
>     if (face == 0) EXPECT_GE(f.share(), 0.99);
>     if (face == 1) {
>       EXPECT_EQ(f.covered, 0U);
>       EXPECT_TRUE(f.flagged());
>     }
>     if (face >= 2) {
>       // Half of each of these lies beyond x = 0. The true share is counted on the same points.
>       std::uint64_t all = 0;
>       std::uint64_t near_side = 0;
>       for (std::size_t i = 0; i < points.size(); ++i) {
>         if (faces[i].bits != f.face.bits) continue;
>         ++all;
>         near_side += points[i].x <= 0.0 ? 1 : 0;
>       }
>       const double truth = static_cast<double>(near_side) / static_cast<double>(all);
>       EXPECT_NEAR(f.share(), truth, 0.02) << "face " << face;
>       EXPECT_NEAR(f.share(), 0.5, 0.03) << "face " << face;
>     }
>   }
>   EXPECT_EQ(c.flagged, 1U);
> }
>
> TEST(Scan, TheDistanceToATriangleIsExactInEveryRegion) {
>   const Vec3 a{0.0, 0.0, 0.0};
>   const Vec3 b{4.0, 0.0, 0.0};
>   const Vec3 c{0.0, 3.0, 0.0};
>   EXPECT_NEAR(fg::scan::distance_to_triangle({1.0, 1.0, 2.0}, a, b, c), 2.0, 1e-15);    // inside
>   EXPECT_NEAR(fg::scan::distance_to_triangle({-3.0, -4.0, 0.0}, a, b, c), 5.0, 1e-15);  // corner a
>   EXPECT_NEAR(fg::scan::distance_to_triangle({2.0, -1.5, 0.0}, a, b, c), 1.5, 1e-15);   // side ab
>   EXPECT_NEAR(fg::scan::distance_to_triangle({7.0, 0.0, 4.0}, a, b, c), 5.0, 1e-15);    // corner b
>   EXPECT_NEAR(fg::scan::distance_to_triangle({4.0, 3.0, 0.0}, a, b, c), 2.4, 1e-15);    // side bc
>   EXPECT_NEAR(fg::scan::distance_to_triangle({1.0, 1.0, 0.0}, a, a, a), std::sqrt(2.0), 1e-15);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Memory_4]] - `imports` [EXTRACTED]
- [[Part_5]] - `contains` [EXTRACTED]
- [[TEST()_38]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[compare.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[export.h]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[made()_3]] - `contains` [EXTRACTED]
- [[points_of()_1]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[scan_of()]] - `contains` [EXTRACTED]
- [[stl.h]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]
- [[witness.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185