---
source_file: "tests/oracle_test.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# oracle_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/oracle_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/oracle_test.cpp) · 288 lines

Recent commits:

- 2026-12-05 · `985b8e19` · tests: the outside check, volumes of thirteen SolidCraft reference parts

Opening comment:

```cpp
// The outside check (P2 criterion 29, docs/specs/P2.md): volumes that are not mine.
//
// Thirteen reference parts of SolidCraft's test suite, each with a volume worked out by hand
// there. Here each is built from primitives and Booleans, stored as a shape file, loaded, and
// its volume is estimated from the signs of the field at 1,000,000 seeded points. The estimate
// must be within four standard errors of their number.
//
// The parts (what each one is) and the expected numbers below are taken from SolidCraft,
// tests/oracle/<case>/expected.json, licence MIT OR Apache-2.0. The notice is in
// tests/data/oracle/NOTICE.md. Nothing else of SolidCraft is used.
```

> [!abstract]- Full source (288 lines)
> ```cpp
> // The outside check (P2 criterion 29, docs/specs/P2.md): volumes that are not mine.
> //
> // Thirteen reference parts of SolidCraft's test suite, each with a volume worked out by hand
> // there. Here each is built from primitives and Booleans, stored as a shape file, loaded, and
> // its volume is estimated from the signs of the field at 1,000,000 seeded points. The estimate
> // must be within four standard errors of their number.
> //
> // The parts (what each one is) and the expected numbers below are taken from SolidCraft,
> // tests/oracle/<case>/expected.json, licence MIT OR Apache-2.0. The notice is in
> // tests/data/oracle/NOTICE.md. Nothing else of SolidCraft is used.
> #include <gtest/gtest.h>
>
> #include <cmath>
> #include <cstdio>
> #include <cstdlib>
> #include <filesystem>
> #include <fstream>
> #include <iostream>
> #include <random>
> #include <span>
> #include <sstream>
> #include <string>
> #include <vector>
>
> #include "brep_support.h"
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/graph/shape.h"
>
> namespace {
>
> using fg::graph::Graph;
> using fg::graph::Kind;
> using fg::graph::NodeId;
>
> // A box between two corners, and a cylinder along z between two heights: the primitives of the
> // graph are centred on the origin, so each is moved to its place.
> NodeId box(Graph& g, double x0, double y0, double z0, double x1, double y1, double z1) {
>   const NodeId b = g.add(Kind::Box, {}, {x1 - x0, y1 - y0, z1 - z0});
>   return g.add(Kind::Transform, {b}, {(x0 + x1) / 2.0, (y0 + y1) / 2.0, (z0 + z1) / 2.0});
> }
> NodeId cylinder(Graph& g, double x, double y, double z0, double z1, double radius) {
>   const NodeId c = g.add(Kind::Cylinder, {}, {2.0 * radius, z1 - z0});
>   return g.add(Kind::Transform, {c}, {x, y, (z0 + z1) / 2.0});
> }
> // A cone along z: radius r0 at z0 and r1 at z1.
> NodeId cone(Graph& g, double x, double y, double z0, double r0, double z1, double r1) {
>   const NodeId c = g.add(Kind::Cone, {}, {2.0 * r0, 2.0 * r1, z1 - z0});
>   return g.add(Kind::Transform, {c}, {x, y, (z0 + z1) / 2.0});
> }
> // A Boolean of the parts, in their order.
> NodeId combine(Graph& g, Kind kind, const std::vector<NodeId>& parts) {
>   return g.add(kind, std::span<const NodeId>(parts), std::span<const fg::graph::Scalar>());
> }
>
> struct Case {
>   const char* id;           // SolidCraft's name of the case
>   double volume;            // their volume_mm3
>   double lo[3], hi[3];      // their bbox
>   NodeId (*build)(Graph&);  // the part, built here; a tool that cuts through reaches 1 mm beyond
> };
>
> const Case kCases[] = {
>     {"01-box",
>      24000.0,
>      {0, 0, 0},
>      {40, 30, 20},
>      [](Graph& g) { return box(g, 0, 0, 0, 40, 30, 20); }},
>     {"02-cylinder",
>      35342.917352885175,
>      {-15, -15, 0},
>      {15, 15, 50},
>      [](Graph& g) { return cylinder(g, 0, 0, 0, 50, 15); }},
>     {"03-box-through-hole",
>      45738.05328941535,
>      {0, 0, 0},
>      {60, 40, 20},
>      [](Graph& g) {
>        const NodeId block = box(g, 0, 0, 0, 60, 40, 20);
>        return combine(g, Kind::Difference, {block, cylinder(g, 30, 20, -1, 21, 6)});
>      }},
>     {"10-rect-pattern-holes",
>      29803.53996706153,
>      {0, 0, 0},
>      {90, 70, 5},
>      [](Graph& g) {
>        std::vector<NodeId> parts{box(g, 0, 0, 0, 90, 70, 5)};
>        for (int i = 0; i < 4; ++i) {
>          for (int j = 0; j < 3; ++j) {
>            parts.push_back(cylinder(g, 15.0 + 20.0 * i, 15.0 + 20.0 * j, -1, 6, 3));
>          }
>        }
>        return combine(g, Kind::Difference, parts);
>      }},
>     {"11-circular-pattern-flange",
>      66758.84388878311,
>      {-50, -50, 0},
>      {50, 50, 10},
>      [](Graph& g) {
>        std::vector<NodeId> parts{cylinder(g, 0, 0, 0, 10, 50), cylinder(g, 0, 0, -1, 11, 15)};
>        // Six holes on a circle of radius 40, 60 degrees apart. Written with a square root, not
>        // with a sine and a cosine, so that every platform builds the same file.
>        const double up = 20.0 * std::sqrt(3.0);
>        const double at[6][2] = {{40, 0}, {20, up}, {-20, up}, {-40, 0}, {-20, -up}, {20, -up}};
>        for (const auto& hole : at) {
>          parts.push_back(cylinder(g, hole[0], hole[1], -1, 11, 5));
>        }
>        return combine(g, Kind::Difference, parts);
>      }},
>     {"12-mirror-feature",
>      21392.920065876977,
>      {-30, 0, 0},
>      {30, 30, 25},
>      [](Graph& g) {
>        // The bosses stand on the block. Here they start at its bottom: the same solid, and no
>        // face of one lies in a face of the other.
>        return combine(g, Kind::Union,
>                       {box(g, -30, 0, 0, 30, 30, 10), cylinder(g, 15, 15, 0, 25, 6),
>                        cylinder(g, -15, 15, 0, 25, 6)});
>      }},
>     {"13-combine-join",
>      45571.68026350791,
>      {0, 0, 0},
>      {52, 40, 40},
>      [](Graph& g) {
>        return combine(g, Kind::Union,
>                       {box(g, 0, 0, 0, 40, 40, 20), cylinder(g, 40, 20, 0, 40, 12)});
>      }},
>     {"14-combine-cut",
>      42931.41652942297,
>      {-25, -25, -20},
>      {25, 25, 0},
>      [](Graph& g) {
>        const NodeId block = box(g, -25, -25, -20, 25, 25, 0);
>        return combine(g, Kind::Difference, {block, g.add(Kind::Sphere, {}, {30.0})});
>      }},
>     {"15-combine-intersect",
>      54454.27266222308,
>      {-20, -20, -20},
>      {20, 20, 20},
>      [](Graph& g) {
>        const NodeId cube = g.add(Kind::Box, {}, {40.0, 40.0, 40.0});
>        return combine(g, Kind::Intersection, {cube, g.add(Kind::Sphere, {}, {50.0})});
>      }},
>     {"18-hole-features",
>      33890.710358950084,
>      {0, 0, 0},
>      {60, 40, 15},
>      [](Graph& g) {
>        // The point of the drill: 118 degrees, so 3 / tan(59 degrees) long at radius 3. Written
>        // as its digits, so that every platform builds the same file.
>        const double tip = 1.8025818570826821;
>        return combine(g, Kind::Difference,
>                       {box(g, 0, 0, 0, 60, 40, 15),
>                        // counterbore: radius 7, 5 deep, and radius 4 through
>                        cylinder(g, 15, 20, 10, 16, 7), cylinder(g, 15, 20, -1, 16, 4),
>                        // countersink: 90 degrees from radius 6 at the top to 3, and radius 3
>                        // through. The cone goes on widening above the plate.
>                        cone(g, 35, 20, 12, 3, 16, 7), cylinder(g, 35, 20, -1, 16, 3),
>                        // blind hole: radius 3, 10 deep to the shoulder, then the point
>                        cylinder(g, 50, 20, 5, 16, 3), cone(g, 50, 20, 5.0 - tip, 0, 5, 3)});
>      }},
>     {"38-coincident-cylinders",
>      15707.963267948966,
>      {-10, -10, 0},
>      {10, 10, 50},
>      [](Graph& g) {
>        return combine(g, Kind::Union,
>                       {cylinder(g, 0, 0, 0, 30, 10), cylinder(g, 0, 0, 20, 50, 10)});
>      }},
>     {"40-box-sphere-torus",
>      36287.43285471473,
>      {-30, -30, -12},
>      {30, 30, 12},
>      [](Graph& g) {
>        const NodeId body = combine(
>            g, Kind::Union, {box(g, -30, -30, -10, 30, 30, 0), g.add(Kind::Sphere, {}, {24.0})});
>        return combine(g, Kind::Difference, {body, g.add(Kind::Torus, {}, {44.0, 8.0})});
>      }},
>     {"43-cut-splits-body",
>      28000.0,
>      {0, 0, 0},
>      {80, 20, 20},
>      [](Graph& g) {
>        const NodeId bar = box(g, 0, 0, 0, 80, 20, 20);
>        return combine(g, Kind::Difference, {bar, box(g, 35, -5, -5, 45, 25, 25)});
>      }},
> };
>
> std::filesystem::path file_of(const Case& c) {
>   return std::filesystem::path(FG_TEST_DATA_DIR) / "oracle" / (std::string(c.id) + ".shape.json");
> }
>
> std::string read_file(const std::filesystem::path& path) {
>   std::ifstream in(path, std::ios::binary);
>   std::ostringstream all;
>   all << in.rdbuf();
>   return all.str();
> }
>
> // The stored shape files are the ones built above. To write them again run the tests once with
> // FG_UPDATE_SHAPES=1 and read the difference before committing it.
> TEST(OutsideCheck, TheStoredShapeFilesAreThePartsBuiltHere) {
> #ifdef _MSC_VER
> #pragma warning(push)
> #pragma warning(disable : 4996)  // getenv: read before any thread exists
> #endif
>   const char* const update = std::getenv("FG_UPDATE_SHAPES");
> #ifdef _MSC_VER
> #pragma warning(pop)
> #endif
>   for (const Case& c : kCases) {
>     fg::graph::Shape shape;
>     shape.root = c.build(shape.graph);
>     const fg::graph::Node named = [&] {
>       fg::graph::Node n = *shape.graph.find(shape.root);
>       n.name = c.id;
>       return n;
>     }();
>     shape.graph = shape.graph.with_node(named);
>     const std::string text = fg::graph::to_json(shape);
>     if (update != nullptr && std::string(update) == "1") {
>       std::ofstream(file_of(c), std::ios::binary) << text;
>     }
>     EXPECT_EQ(read_file(file_of(c)), text) << c.id;
>   }
> }
>
> TEST(OutsideCheck, VolumesAgreeWithSolidCraftsWithinFourStandardErrors) {
>   // The criterion names 1,000,000 points: FG_TEST_TIER=full. The quick run takes a tenth of
>   // them and is held to the same four standard errors, which are then about three times wider.
>   const std::size_t n = fg::test::full_tier() ? 1'000'000 : 100'000;
>   fg::api::EngineConfig config;
>   config.threads = 4;
>   const auto engine = fg::api::Engine::create(config);
>   std::uint64_t index = 0;
>   double worst = 0.0;
>   for (const Case& c : kCases) {
>     SCOPED_TRACE(c.id);
>     const auto load = engine->load_file(file_of(c).string());
>     ASSERT_EQ(load->wait(), fg::api::JobState::Succeeded) << load->failure();
>     const auto scene = load->scene();
>     ASSERT_NE(scene->program, nullptr);
>     ASSERT_FALSE(scene->diagnostics.has_errors());
>
>     // Seeded points, evenly spread in the box their file gives for the part.
>     std::mt19937_64 rng(0x5eed'2c29ULL + index++);
>     const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>     std::vector<fg::Vec3> points(n);
>     for (fg::Vec3& p : points) {
>       const double ux = unit();
>       const double uy = unit();
>       const double uz = unit();
>       p = {c.lo[0] + ux * (c.hi[0] - c.lo[0]), c.lo[1] + uy * (c.hi[1] - c.lo[1]),
>            c.lo[2] + uz * (c.hi[2] - c.lo[2])};
>     }
>     const auto job = engine->evaluate(scene, std::move(points));
>     ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded) << job->failure();
>     std::size_t inside = 0;
>     std::size_t undecided = 0;  // the sign is within the bound of the answer
>     std::size_t unknown = 0;
>     for (const fg::eval::Sample& s : job->samples()) {
>       unknown += s.status == fg::eval::Status::Unknown ? 1 : 0;
>       undecided += std::abs(s.value) <= s.error_bound ? 1 : 0;
>       inside += s.value < 0.0 ? 1 : 0;
>     }
>     EXPECT_EQ(unknown, 0U);
>     const double box_volume = (c.hi[0] - c.lo[0]) * (c.hi[1] - c.lo[1]) * (c.hi[2] - c.lo[2]);
>     const double share = static_cast<double>(inside) / static_cast<double>(n);
>     const double estimate = box_volume * share;
>     const double standard_error =
>         box_volume * std::sqrt(share * (1.0 - share) / static_cast<double>(n));
>     const double off = estimate - c.volume;
>     // A part that fills its box has no error to allow for: every point must be inside.
>     EXPECT_LE(std::abs(off), 4.0 * standard_error + 1e-9 * c.volume);
>     const double in_errors = standard_error > 0.0 ? off / standard_error : 0.0;
>     worst = std::max(worst, std::abs(in_errors));
>     char line[240];
>     std::snprintf(line, sizeof line,
>                   "[ outside  ] %-27s theirs %10.2f  mine %10.2f  off %+8.2f mm3 = %+5.2f "
>                   "standard errors (one is %.2f); %zu points undecided\n",
>                   c.id, c.volume, estimate, off, in_errors, standard_error, undecided);
>     std::cout << line;
>   }
>   std::cout << "[ outside  ] " << std::size(kCases) << " parts, " << n
>             << " points each; the worst is " << worst << " standard errors off\n";
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Case_1]] - `contains` [EXTRACTED]
- [[Criterion 29 passes thirteen SolidCraft parts at 1,000,000 points each, all within four standard errors, the worst 2.47]] - `references` [INFERRED]
- [[L14 the outside check uses thirteen reference parts of SolidCraft under the MIT licence, built from our own primitives]] - `rationale_for` [INFERRED]
- [[TEST()_4]] - `contains` [EXTRACTED]
- [[The thirteen reference parts and their expected volumes and boxes come from SolidCraft's testsoracle at commit 7acdfad (cases 01, 02, 03, 10 to 15, 18, 38, 40 and 43), every one marked analytic there]] - `references` [EXTRACTED]
- [[box()_1]] - `contains` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[combine()]] - `contains` [EXTRACTED]
- [[cone()]] - `contains` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[cylinder()]] - `contains` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - `references` [EXTRACTED]
- [[file_of()]] - `contains` [EXTRACTED]
- [[filesystem]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[read_file()_2]] - `contains` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[span_15]] - `imports` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[string_64]] - `imports` [EXTRACTED]
- [[vector_66]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types