---
source_file: "tests/recognise_test.cpp"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# recognise_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/recognise_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/recognise_test.cpp) · 250 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Step #23: round features recognised on an imported part (docs/specs/PHASE_1_5.md, marks 122 to
// 124). The parts are generated files whose features are known, because
// tools/gen_step_fixtures.py made them: plate_features.stp for the clean kinds and the floors that
// are not read, bracket.stp for walls that do not go all the way round, and
// cylinder_cross_hole.stp for walls that are crossed.
```

> [!abstract]- Full source (250 lines)
> ```cpp
> // Step #23: round features recognised on an imported part (docs/specs/PHASE_1_5.md, marks 122 to
> // 124). The parts are generated files whose features are known, because
> // tools/gen_step_fixtures.py made them: plate_features.stp for the clean kinds and the floors that
> // are not read, bracket.stp for walls that do not go all the way round, and
> // cylinder_cross_hole.stp for walls that are crossed.
> #include <gtest/gtest.h>
>
> #include <cmath>
> #include <iostream>
> #include <iterator>
> #include <memory>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/feature/recognise.h"
>
> namespace {
>
> using fg::Vec3;
> using fg::feature::Recognition;
> using fg::feature::RoundEnd;
> using fg::feature::RoundFeature;
> using fg::feature::RoundFeatures;
> using fg::feature::RoundKind;
>
> struct Read {
>   std::shared_ptr<const fg::api::Scene> scene;
>   RoundFeatures found;
>   const fg::brep::FaceSet* set = nullptr;
> };
>
> Read read(const std::string& file) {
>   Read out;
>   const auto engine = fg::api::Engine::create();
>   const auto job = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/step/" + file);
>   EXPECT_EQ(job->wait(), fg::api::JobState::Succeeded) << file << ": " << job->failure();
>   out.scene = job->scene();
>   if (out.scene == nullptr || out.scene->solids.empty()) {
>     ADD_FAILURE() << file << " holds no solid";
>     return out;
>   }
>   const fg::api::SceneSolid& solid = out.scene->solids[0];
>   out.set = solid.set.get();
>   out.found =
>       fg::feature::recognise(out.scene->import.parts[solid.part].model, solid.solid, *solid.set);
>   return out;
> }
>
> // What the generator made, as tools/gen_step_fixtures.py lists it (PLATE_FEATURES): the plate is
> // 10 thick, its top at z = 10.
> struct Made {
>   const char* what;
>   RoundKind kind;
>   Recognition state;
>   double x, y;
>   double radius;     // at `from`
>   double radius_to;  // at `to`
>   double z_from, z_to;
>   bool through;
>   std::size_t faces;
> };
> const Made kPlate[] = {
>     {"hole", RoundKind::Hole, Recognition::Recognized, 12, 12, 3.0, 3.0, 0, 10, true, 1},
>     {"hole in two halves", RoundKind::Hole, Recognition::Recognized, 30, 12, 4.0, 4.0, 0, 10, true,
>      2},
>     {"blind hole", RoundKind::Hole, Recognition::Recognized, 48, 12, 3.5, 3.5, 4, 10, false, 1},
>     {"countersunk hole", RoundKind::Hole, Recognition::Recognized, 66, 12, 2.5, 2.5, 0, 7.5, true,
>      1},
>     {"its countersink", RoundKind::Countersink, Recognition::Recognized, 66, 12, 2.5, 5.0, 7.5, 10,
>      false, 1},
>     {"hole under a counterbore", RoundKind::Hole, Recognition::Recognized, 12, 34, 2.75, 2.75, 0, 6,
>      true, 1},
>     {"counterbore", RoundKind::Hole, Recognition::Unsupported, 12, 34, 5.0, 5.0, 6, 10, false, 1},
>     {"drilled hole", RoundKind::Hole, Recognition::Unsupported, 30, 34, 3.0, 3.0, 5, 10, false, 1},
>     {"its point", RoundKind::Cone, Recognition::Unsupported, 30, 34, 0.0, 3.0, 3.5, 5, false, 1},
>     {"boss", RoundKind::Boss, Recognition::Recognized, 48, 34, 4.0, 4.0, 10, 16, false, 1},
>     {"pin in two halves", RoundKind::Boss, Recognition::Recognized, 66, 34, 2.0, 2.0, 10, 18, false,
>      2},
> };
>
> bool is(const RoundFeature& f, const Made& m) {
>   const auto near = [](double a, double b) { return std::abs(a - b) <= 1e-9; };
>   if (f.kind != m.kind) return false;
>   if (!near(f.from.x, m.x) || !near(f.from.y, m.y) || !near(f.to.x, m.x) || !near(f.to.y, m.y)) {
>     return false;
>   }
>   if (!near(f.radius, m.radius) || !near(f.radius_to, m.radius_to)) return false;
>   // A through hole may run either way.
>   const bool as_made = near(f.from.z, m.z_from) && near(f.to.z, m.z_to);
>   const bool turned = near(f.from.z, m.z_to) && near(f.to.z, m.z_from);
>   return as_made || (m.through && turned);
> }
>
> // Marks 122 and 123 on the generated part: every clean feature is found, nothing is found that is
> // not there, and no boss or half of a wall is a hole.
> TEST(Recognise, FindsEveryCleanFeatureOfTheGeneratedPlateAndNothingElse) {
>   const Read part = read("plate_features.stp");
>   ASSERT_NE(part.set, nullptr);
>   const RoundFeatures& found = part.found;
>   ASSERT_EQ(found.list.size(), std::size(kPlate)) << "one entry a wall, however many faces";
>   int made_recognized = 0;
>   int hit = 0;
>   std::vector<int> used(found.list.size(), 0);
>   for (const Made& m : kPlate) {
>     made_recognized += m.state == Recognition::Recognized ? 1 : 0;
>     int matches = 0;
>     for (std::size_t i = 0; i < found.list.size(); ++i) {
>       const RoundFeature& f = found.list[i];
>       if (!is(f, m)) continue;
>       ++matches;
>       ++used[i];
>       EXPECT_EQ(f.state, m.state) << m.what << ": " << f.reason;
>       EXPECT_EQ(f.faces.size(), m.faces) << m.what;
>       EXPECT_EQ(f.through, m.through) << m.what;
>       EXPECT_EQ(f.material, m.kind == RoundKind::Boss) << m.what;
>       EXPECT_EQ(f.reason.empty(), m.state == Recognition::Recognized) << m.what;
>       EXPECT_EQ(f.round, 1.0) << m.what;
>       hit += f.state == Recognition::Recognized && m.state == Recognition::Recognized ? 1 : 0;
>     }
>     EXPECT_EQ(matches, 1) << m.what;
>   }
>   for (std::size_t i = 0; i < used.size(); ++i) {
>     EXPECT_EQ(used[i], 1) << "entry " << i << " is not a feature the generator made";
>   }
>   EXPECT_EQ(found.recognized, static_cast<std::uint32_t>(made_recognized));
>   EXPECT_EQ(hit, made_recognized);
>   EXPECT_EQ(found.ambiguous, 0U);
>   EXPECT_EQ(found.unsupported, 3U);
>   // The countersink names its hole.
>   for (const RoundFeature& f : found.list) {
>     if (f.kind != RoundKind::Countersink) continue;
>     ASSERT_LT(f.of, found.list.size());
>     EXPECT_EQ(found.list[f.of].kind, RoundKind::Hole);
>     EXPECT_NEAR(found.list[f.of].radius, 2.5, 1e-9);
>     EXPECT_EQ(f.end_from, RoundEnd::Wall);
>     EXPECT_EQ(f.end_to, RoundEnd::Open);
>   }
>   // No boss is a hole: every wall with the material inside is a boss, and the other way round.
>   int holes = 0;
>   int bosses = 0;
>   for (const RoundFeature& f : found.list) {
>     if (f.kind == RoundKind::Hole) {
>       EXPECT_FALSE(f.material);
>       ++holes;
>     }
>     if (f.kind == RoundKind::Boss) {
>       EXPECT_TRUE(f.material);
>       ++bosses;
>     }
>   }
>   EXPECT_EQ(holes, 7);
>   EXPECT_EQ(bosses, 2);
>   std::cout << "[ measured ] plate_features.stp: " << found.list.size() << " round walls, "
>             << found.recognized << " recognized of " << made_recognized
>             << " made (recall and precision 100%), " << found.unsupported << " unsupported, "
>             << found.asked << " questions to the field\n";
> }
>
> // Mark 123, the second check: a recognized hole is empty along its axis and has material round
> // it, by counting crossings along rays, which uses neither the recogniser nor a face's normal.
> TEST(Recognise, ARecognizedHoleIsEmptyInsideByRaysAndABossIsFull) {
>   for (const char* file : {"plate_features.stp", "bracket.stp"}) {
>     const Read part = read(file);
>     ASSERT_NE(part.set, nullptr);
>     int checked = 0;
>     for (const RoundFeature& f : part.found.list) {
>       if (f.state != Recognition::Recognized) continue;
>       if (f.kind != RoundKind::Hole && f.kind != RoundKind::Boss) continue;
>       const Vec3 middle = 0.5 * (f.from + f.to);
>       const fg::brep::Tri inside = part.set->inside_by_rays(middle);
>       EXPECT_EQ(inside, f.material ? fg::brep::Tri::Yes : fg::brep::Tri::No)
>           << file << ": the axis of a " << fg::feature::round_kind_name(f.kind);
>       ++checked;
>     }
>     EXPECT_GT(checked, 0) << file;
>   }
> }
>
> // Mark 124: what is not a clean feature is never `recognized`, and says why.
> TEST(Recognise, WallsThatAreCrossedOrPartOfTheWayRoundAreNotRecognized) {
>   {
>     // The bent plate: two holes (one with its wall in two halves), and the two quarter walls of
>     // its bend, which are no holes and no bosses.
>     const Read part = read("bracket.stp");
>     ASSERT_NE(part.set, nullptr);
>     int holes = 0;
>     int quarter = 0;
>     for (const RoundFeature& f : part.found.list) {
>       if (f.kind == RoundKind::Hole) {
>         EXPECT_EQ(f.state, Recognition::Recognized) << f.reason;
>         EXPECT_TRUE(f.through);
>         ++holes;
>       } else {
>         EXPECT_EQ(f.kind, RoundKind::RoundWall);
>         EXPECT_EQ(f.state, Recognition::Unsupported);
>         EXPECT_NEAR(f.round, 0.25, 1.0 / 72) << f.reason;
>         EXPECT_NE(f.reason.find("of 360 degrees"), std::string::npos) << f.reason;
>         ++quarter;
>       }
>     }
>     EXPECT_EQ(holes, 2);
>     EXPECT_EQ(quarter, 2);
>   }
>   {
>     // A round bar with a hole drilled across it: the bar's wall is crossed, and the hole leaves
>     // through a face that is not flat.
>     const Read part = read("cylinder_cross_hole.stp");
>     ASSERT_NE(part.set, nullptr);
>     ASSERT_EQ(part.found.list.size(), 2U);
>     for (const RoundFeature& f : part.found.list) {
>       EXPECT_NE(f.state, Recognition::Recognized);
>       EXPECT_FALSE(f.reason.empty());
>       if (f.material) {
>         EXPECT_EQ(f.state, Recognition::Ambiguous) << f.reason;
>         EXPECT_NE(f.reason.find("crosses"), std::string::npos) << f.reason;
>       } else {
>         EXPECT_EQ(f.state, Recognition::Unsupported) << f.reason;
>         EXPECT_NE(f.reason.find("not a circle"), std::string::npos) << f.reason;
>       }
>     }
>     EXPECT_EQ(part.found.recognized, 0U);
>   }
>   {
>     // A plain round bar is a round body, not a boss on a face.
>     const Read part = read("cylinder_seam.stp");
>     ASSERT_NE(part.set, nullptr);
>     ASSERT_EQ(part.found.list.size(), 1U);
>     EXPECT_EQ(part.found.list[0].kind, RoundKind::Boss);
>     EXPECT_EQ(part.found.list[0].state, Recognition::Unsupported);
>     EXPECT_NE(part.found.list[0].reason.find("round body"), std::string::npos);
>   }
> }
>
> // The list is written the same way for every client, and reading it twice gives the same list.
> TEST(Recognise, TheListIsTheSameEveryTimeAndAsJson) {
>   const Read a = read("plate_features.stp");
>   const Read b = read("plate_features.stp");
>   EXPECT_EQ(a.found, b.found);
>   fg::JsonWriter w;
>   fg::feature::write_json(a.found, w);
>   const std::string text = w.take();
>   EXPECT_NE(text.find("\"kind\": \"countersink\""), std::string::npos) << text.substr(0, 400);
>   EXPECT_NE(text.find("\"state\": \"unsupported\""), std::string::npos);
>   EXPECT_NE(text.find("\"recognized\": 8"), std::string::npos);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Made_1]] - `contains` [EXTRACTED]
- [[Memory_5]] - `imports` [EXTRACTED]
- [[Read]] - `contains` [EXTRACTED]
- [[TEST()_30]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[is()_1]] - `contains` [EXTRACTED]
- [[iterator]] - `imports` [EXTRACTED]
- [[read()_4]] - `contains` [EXTRACTED]
- [[recognise.h]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344