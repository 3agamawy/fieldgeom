---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# cli_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/cli_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp) · 1,198 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-09 · `20a7aac99` · Engine, fg and the service take --overlap-check all|freeform
- 2026-12-09 · `712331290` · fg view test: the processor line now says why the card was not used
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-08 · `68ff55b4a` · fg simulate: does a tool come too close to a part or its fixture?
- 2026-12-07 · `ff5a1bbd8` · Engine: designed parts give exact distances and run on the GPU
- 2026-12-07 · `a17c305d6` · fg view and fg probe use the GPU
- 2026-12-07 · `0663b9c53` · fg view: the fingerprint of every solid, with its equation
- 2026-12-07 · `8a876e348` · fg fingerprint
- and 11 earlier

Opening comment:

```cpp
// The `fg` tool: its commands, its exit codes, and the page that `fg view` writes.
```

> [!abstract]- Full source (1,198 lines)
> ```cpp
> // The `fg` tool: its commands, its exit codes, and the page that `fg view` writes.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <bit>
> #include <cmath>
> #include <cstdint>
> #include <cstring>
> #include <filesystem>
> #include <fstream>
> #include <iostream>
> #include <memory>
> #include <sstream>
> #include <string>
> #include <vector>
>
> #include "cli.h"
> #include "fieldgeom/api/checks.h"
> #include "fieldgeom/api/document.h"
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/brep/fingerprint.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/core/json_value.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/io/report.h"
> #include "fieldgeom/io/stl.h"
> #include "fieldgeom/mesh/export.h"
> #include "fieldgeom/query/query.h"
> #include "fieldgeom/step/reader.h"
> #include "view.h"
>
> namespace {
>
> namespace fs = std::filesystem;
>
> std::string data(const std::string& name) {
>   return std::string(FG_TEST_DATA_DIR) + "/step/" + name;
> }
>
> std::string shape(const std::string& name) {
>   return std::string(FG_TEST_DATA_DIR) + "/shape/" + name;
> }
>
> std::string read_file(const fs::path& path) {
>   std::ifstream in(path, std::ios::binary);
>   std::ostringstream all;
>   all << in.rdbuf();
>   return all.str();
> }
>
> std::size_t count(std::string_view text, std::string_view what) {
>   std::size_t n = 0;
>   for (std::size_t at = text.find(what); at != std::string_view::npos;
>        at = text.find(what, at + what.size())) {
>     ++n;
>   }
>   return n;
> }
>
> // A folder of its own for one test, empty at the start.
> fs::path fresh_folder(const std::string& name) {
>   const fs::path dir = fs::path(testing::TempDir()) / ("fg_cli_test_" + name);
>   fs::remove_all(dir);
>   return dir;
> }
>
> // What one command did. (Not "Run": a test body sees testing::Test::Run under that name.)
> struct Ran {
>   int code = 0;
>   std::string out, err;
> };
> Ran run(const std::vector<std::string>& args) {
>   Ran r;
>   r.code = fg::cli::run(args, r.out, r.err);
>   return r;
> }
>
> TEST(Cli, SaysHowItIsUsed) {
>   Ran r = run({});
>   EXPECT_EQ(r.code, 1);
>   EXPECT_NE(r.out.find("fg inspect <file>"), std::string::npos);
>   r = run({"help"});
>   EXPECT_EQ(r.code, 0);
>   EXPECT_NE(r.out.find("fg view <file>"), std::string::npos);
>   EXPECT_NE(r.out.find("fg probe <file>"), std::string::npos);
>   r = run({"version"});
>   EXPECT_EQ(r.code, 0);
>   EXPECT_NE(r.out.find(FG_EXPECTED_VERSION_STRING), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("engine interface 0.5.0"), std::string::npos) << r.out;
> }
>
> TEST(Cli, WrongUsageIsAnErrorWithAReason) {
>   for (const std::vector<std::string>& args :
>        std::vector<std::vector<std::string>>{{"frobnicate"},
>                                              {"inspect"},
>                                              {"inspect", "a.stp", "b.stp"},
>                                              {"inspect", "a.stp", "--yaml"},
>                                              {"view"},
>                                              {"view", "--out"},
>                                              {"view", "--out", "somewhere"}}) {
>     const Ran r = run(args);
>     EXPECT_EQ(r.code, 1) << args[0];
>     EXPECT_TRUE(r.out.empty()) << r.out;
>     EXPECT_NE(r.err.find("fg"), std::string::npos);
>     EXPECT_NE(r.err.find("usage:"), std::string::npos) << r.err;
>   }
> }
>
> TEST(Cli, InspectSaysWhatIsInAFile) {
>   Ran r = run({"inspect", data("box.stp")});
>   EXPECT_EQ(r.code, 0);
>   EXPECT_TRUE(r.err.empty());
>   EXPECT_NE(r.out.find("Model: 1 part, 1 solid (1 closed), 6 faces, 12 edges, 8 vertices"),
>             std::string::npos)
>       << r.out;
>   r = run({"inspect", "--json", data("box.stp")});
>   EXPECT_EQ(r.code, 0);
>   EXPECT_EQ(r.out.rfind("{\n  \"report_version\": 2,", 0), 0u) << r.out.substr(0, 80);
> }
>
> TEST(Cli, TheExitCodeSaysWhetherTheModelHasErrors) {
>   EXPECT_EQ(run({"inspect", data("box.stp")}).code, 0);
>   EXPECT_EQ(run({"inspect", data("box_bspline.stp")}).code, 0) << "warnings are not errors";
>   EXPECT_EQ(run({"inspect", data("box_missing_face.stp")}).code, 2);
>   const Ran r = run({"inspect", data("no_such_file.stp")});
>   EXPECT_EQ(r.code, 1);
>   EXPECT_TRUE(r.out.empty());
>   EXPECT_NE(r.err.find("cannot open"), std::string::npos) << r.err;
> }
>
> // A number as the tool's JSON writes it.
> std::string json_number(double v) {
>   fg::JsonWriter w;
>   w.number(v);
>   std::string text = w.take();
>   while (!text.empty() && (text.back() == '\n' || text.back() == '\r')) text.pop_back();
>   return text;
> }
>
> TEST(Cli, FingerprintPrintsTheCodeAndTheEquation) {
>   Ran r = run({"fingerprint", data("box.stp"), data("box_metre.stp"), "--check"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_EQ(count(r.out, "  checked, "), 2U) << r.out;
>   const std::string code = r.out.substr(r.out.find("FG1-"), 39);
>   EXPECT_EQ(count(r.out, code), 2U) << r.out;
>
>   r = run({"fingerprint", data("box.stp"), "--equation"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_GE(count(r.out, code), 2U) << r.out;  // on the line of the solid and in the equation
>
>   r = run({"fingerprint", data("box_missing_face.stp"), "--check"});
>   EXPECT_EQ(r.code, 2) << r.out << r.err;
>   EXPECT_NE(r.out.find("FG1-PART-"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("INCOMPLETE: "), std::string::npos) << r.out;
>   EXPECT_EQ(count(r.out, "  checked, "), 0U) << r.out;
>
>   EXPECT_EQ(run({"fingerprint"}).code, 1);
>   EXPECT_EQ(run({"fingerprint", data("box.stp"), "--what"}).code, 1);
>   EXPECT_EQ(run({"fingerprint", data("no_such_file.stp")}).code, 1);
> }
>
> TEST(Cli, ProbeSaysWhatTheFieldIsAtAPoint) {
>   // box.stp is the box from (0, 0, 0) to (40, 30.5, 12.7): this point is 3 mm off its face x = 0.
>   Ran r = run({"probe", data("box.stp"), "-3", "10", "5"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   // The value is the middle of an enclosure, so its last digits need not be those of 3.
>   EXPECT_NE(r.out.find("value        3"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find(" mm, outside"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("status       certified"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("part         \"box\""), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("ADVANCED_FACE"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("plane"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("face id      01"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("(imported_face)"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("closest      (0, 10, 5)"), std::string::npos) << r.out;
>   EXPECT_EQ(r.out.find("occurrence"), std::string::npos) << "the box is placed by nothing";
>
>   r = run({"probe", data("box.stp"), "20", "15", "6"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_NE(r.out.find("value        -6"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find(" mm, inside"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("gradient     (0, 0, -1)"), std::string::npos) << r.out;
> }
>
> // --overlap-check (plans/P6.md, item 4). box_overlapping.stp holds two boxes in one shell: exact
> // faces only, so the search before found nothing there.
> TEST(Cli, ProbeAndViewTakeTheOverlapCheck) {
>   Ran r = run({"probe", data("box_overlapping.stp"), "-3", "10", "5"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_NE(r.err.find("face_set.crossing"), std::string::npos) << "every solid is the default";
>   r = run({"probe", data("box_overlapping.stp"), "-3", "10", "5", "--overlap-check", "all"});
>   EXPECT_NE(r.err.find("face_set.crossing"), std::string::npos) << r.err;
>   r = run({"probe", data("box_overlapping.stp"), "-3", "10", "5", "--overlap-check", "freeform"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_EQ(r.err.find("face_set.crossing"), std::string::npos) << r.err;
>   for (const std::vector<std::string>& args : std::vector<std::vector<std::string>>{
>            {"probe", data("box.stp"), "0", "0", "0", "--overlap-check", "some"},
>            {"probe", data("box.stp"), "0", "0", "0", "--overlap-check"},
>            {"view", data("box.stp"), "--overlap-check", "none"},
>            {"view", data("box.stp"), "--overlap-check"}}) {
>     r = run(args);
>     EXPECT_EQ(r.code, 1) << args[0];
>     EXPECT_NE(r.err.find("--overlap-check takes all or freeform"), std::string::npos) << r.err;
>   }
> }
>
> TEST(Cli, ProbeNamesTheOccurrenceAndWritesJson) {
>   // 3 mm above the top of pin_1 of pinset_1, which stands on the plate at (40, 25, 8).
>   const Ran r = run({"probe", data("assembly_nauo.stp"), "40", "25", "23", "--json"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_NE(r.out.find("\"status\": \"certified\""), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("\"part\": \"pin\""), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("\"occurrence\": \"pinset_1/pin_1\""), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("\"side\": \"outside\""), std::string::npos) << r.out;
>
>   // The numbers are the engine's own, digit for digit.
>   const auto engine = fg::api::Engine::create();
>   const auto load = engine->load_file(data("assembly_nauo.stp"));
>   ASSERT_EQ(load->wait(), fg::api::JobState::Succeeded);
>   const fg::eval::Sample s = fg::query::probe(*load->scene()->program, {40.0, 25.0, 23.0});
>   EXPECT_NEAR(s.value, 3.0, 1e-9);
>   // And so is the provenance record of the face (step #1): a face of the file, in one occurrence.
>   EXPECT_EQ(s.patch.role(), fg::SurfaceRole::ImportedFace);
>   EXPECT_NE(s.patch.parent_b(), 0U) << "the pin is placed";
>   EXPECT_NE(r.out.find("\"provenance\": {\"id\": \"" + fg::to_text(s.patch) +
>                        "\", \"role\": \"imported_face\", \"op_id\": " +
>                        std::to_string(s.patch.op_id()) + ","),
>             std::string::npos)
>       << r.out;
>   EXPECT_NE(r.out.find("\"value\": " + json_number(s.value) + ","), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("\"error_bound\": " + json_number(s.error_bound) + ","), std::string::npos)
>       << r.out;
> }
>
> TEST(Cli, ProbeReadsManyPointsFromAFile) {
>   const fs::path dir = fresh_folder("probe");
>   fs::create_directories(dir);
>   const fs::path points = dir / "points.txt";
>   {
>     std::ofstream out(points, std::ios::binary);
>     out << "# three points, in millimetres\n-3 10 5\n\n20, 15, 6\r\n1e3\t0\t0\n";
>   }
>   Ran r = run({"probe", data("box.stp"), "--points", points.string(), "--json"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_EQ(count(r.out, "\"status\": \"certified\""), 3u) << r.out;
>   EXPECT_NE(r.out.find("\"point\": [-3, 10, 5]"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("\"point\": [20, 15, 6]"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("\"point\": [1000, 0, 0]"), std::string::npos) << r.out;
>   const auto engine = fg::api::Engine::create();
>   const auto load = engine->load_file(data("box.stp"));
>   ASSERT_EQ(load->wait(), fg::api::JobState::Succeeded);
>   const fg::eval::Sample far = fg::query::probe(*load->scene()->program, {1000.0, 0.0, 0.0});
>   EXPECT_NEAR(far.value, 960.0, 1e-9);
>   EXPECT_NE(r.out.find("\"value\": " + json_number(far.value) + ","), std::string::npos) << r.out;
>
>   r = run({"probe", data("box.stp"), "--points", points.string()});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_EQ(count(r.out, "status       certified"), 3u) << r.out;
>
>   // With or without a graphics card: an answer for every point, and a word on who gave them.
>   r = run({"probe", data("box.stp"), "--points", points.string(), "--gpu"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_EQ(count(r.out, "status       certified"), 3u) << r.out;
>   EXPECT_NE(r.err.find("fg probe: the GPU answered "), std::string::npos) << r.err;
>   EXPECT_NE(r.err.find(" of 3 point(s)"), std::string::npos) << r.err;
>
>   // A line that is not a point stops the command and is named.
>   {
>     std::ofstream out(points, std::ios::binary);
>     out << "1 2 3\n4 5\n";
>   }
>   r = run({"probe", data("box.stp"), "--points", points.string()});
>   EXPECT_EQ(r.code, 1);
>   EXPECT_NE(r.err.find("line 2"), std::string::npos) << r.err;
>   EXPECT_TRUE(r.out.empty());
>   fs::remove_all(dir);
> }
>
> TEST(Cli, ProbeRefusesWhatItCannotAnswer) {
>   for (const std::vector<std::string>& args : std::vector<std::vector<std::string>>{
>            {"probe"},
>            {"probe", data("box.stp")},
>            {"probe", data("box.stp"), "1", "2"},
>            {"probe", data("box.stp"), "1", "2", "three"},
>            {"probe", data("box.stp"), "1", "2", "3", "4"},
>            {"probe", data("box.stp"), "1", "2", "inf"},
>            {"probe", data("box.stp"), "--points"},
>            {"probe", data("box.stp"), "--points", data("no_such_points.txt")},
>            {"probe", data("box.stp"), "1", "2", "3", "--points", "p.txt"},
>            {"probe", data("no_such_file.stp"), "1", "2", "3"}}) {
>     const Ran r = run(args);
>     EXPECT_EQ(r.code, 1) << args.size();
>     EXPECT_NE(r.err.find("fg probe: "), std::string::npos) << r.err;
>     EXPECT_TRUE(r.out.empty()) << r.out;
>   }
>   // A model that has errors is still probed, and the exit code says that it has them.
>   Ran r = run({"probe", data("box_missing_face.stp"), "-3", "10", "5"});
>   EXPECT_EQ(r.code, 2) << r.err;
>   EXPECT_NE(r.out.find("status       unknown"), std::string::npos) << r.out;
>   EXPECT_NE(r.err.find("face_set.open"), std::string::npos) << r.err;
>   // A model without a solid has no field.
>   r = run({"probe", data("box_truncated.stp"), "1", "2", "3"});
>   EXPECT_EQ(r.code, 2);
>   EXPECT_NE(r.err.find("nothing to evaluate"), std::string::npos) << r.err;
> }
>
> // A shape file is probed like a STEP file. It has no part and no face of a file to name: the
> // answer names the node of the graph whose surface is nearest.
> TEST(Cli, ProbeAnswersForAShapeFileAndNamesTheNode) {
>   // The block is 40 x 30 x 12 about the origin, with a hole 10 across along z.
>   Ran r = run({"probe", shape("block_with_hole.shape.json"), "25", "0", "0"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_NE(r.out.find("value        5 mm, outside"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("status       certified"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("node         #1 box \"block\", face "), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("closest      (20, 0, 0)"), std::string::npos) << r.out;
>   EXPECT_EQ(r.out.find("part   "), std::string::npos) << "a shape has no parts";
>
>   // In the middle of the hole: outside, 5 mm from the wall the drill made.
>   r = run({"probe", shape("block_with_hole.shape.json"), "0", "0", "0", "--json"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_NE(r.out.find("\"value\": 5,"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("\"side\": \"outside\""), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("\"node\": {\"id\": 2, \"kind\": \"cylinder\", \"name\": \"drill\", "),
>             std::string::npos)
>       << r.out;
>   EXPECT_EQ(r.out.find("\"part\""), std::string::npos) << r.out;
>
>   // A shape file that cannot be read has no field, and the reason is given.
>   const fs::path dir = fresh_folder("probe_shape");
>   fs::create_directories(dir);
>   const fs::path broken = dir / "broken.shape.json";
>   {
>     std::string text = read_file(shape("block_with_hole.shape.json"));
>     const std::size_t at = text.find("\"inputs\": [1, 2]");
>     ASSERT_NE(at, std::string::npos);
>     text.replace(at, 16, "\"inputs\": [1, 7]");
>     std::ofstream out(broken, std::ios::binary);
>     out << text;
>   }
>   r = run({"probe", broken.string(), "0", "0", "0"});
>   EXPECT_EQ(r.code, 2);
>   EXPECT_TRUE(r.out.empty()) << r.out;
>   EXPECT_NE(r.err.find("shape.reference"), std::string::npos) << r.err;
>   EXPECT_NE(r.err.find("nothing to evaluate"), std::string::npos) << r.err;
>   fs::remove_all(dir);
> }
>
> // `fg view` cuts a shape file like any other model. There are no edges to draw, and that is not
> // called "no solid": the shape has a field.
> TEST(Cli, ViewCutsAShapeFile) {
>   const fs::path dir = fresh_folder("view_shape");
>   Ran r =
>       run({"view", shape("block_with_hole.shape.json"), "--out", dir.string(), "--slices", "3"});
>   EXPECT_EQ(r.code, 0) << r.err << r.out;
>   EXPECT_NE(r.out.find("block_with_hole.shape.json: loaded -> "), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("(0 edges, 0 not drawn, 9 slices, "), std::string::npos) << r.out;
>   EXPECT_EQ(r.out.find("no solid"), std::string::npos) << r.out;
>   const std::string page = read_file(dir / "block_with_hole.shape.json.html");
>   EXPECT_EQ(count(page, "\"axis\": "), 9u);
>   // The surfaces the samples name are nodes of the graph, by kind and name.
>   EXPECT_NE(page.find("\"kind\": \"box\", \"name\": \"block\""), std::string::npos);
>   EXPECT_NE(page.find("\"kind\": \"cylinder\", \"name\": \"drill\""), std::string::npos);
>
>   // One that cannot be read is a failure with its reason, and no page is written for it.
>   const fs::path broken = dir / "broken.shape.json";
>   {
>     std::ofstream out(broken, std::ios::binary);
>     out << "{\"fieldgeom_shape\": 1, \"units\": \"inch\", \"root\": 1, \"nodes\": []}";
>   }
>   r = run({"view", broken.string(), "--out", dir.string()});
>   EXPECT_EQ(r.code, 1);
>   EXPECT_NE(r.out.find("broken.shape.json: failed: "), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("shape.units"), std::string::npos) << r.out;
>   EXPECT_FALSE(fs::exists(dir / "broken.shape.json.html"));
>   fs::remove_all(dir);
> }
>
> // `fg features`: what the shape is as a design. Every feature with its state, every surface
> // accounted for, every reference counted by how it was resolved.
> TEST(Cli, FeaturesListsEveryFeatureWithItsStateAndAccountsForEverySurface) {
>   Ran r = run({"features", shape("block_with_hole_feature.shape.json")});
>   EXPECT_EQ(r.code, 0) << r.err << r.out;
>   EXPECT_NE(r.out.find("2 features, 1 datum, 1 parameter"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("#1 \"block\", base: ok"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("#2 \"H1\", hole: ok"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("wall     face 0 of cylinder #2 \"drill\": all the way round"),
>             std::string::npos)
>       << r.out;
>   EXPECT_NE(r.out.find("exit     face 1 of cylinder #2 \"drill\": an opening"), std::string::npos)
>       << r.out;
>   EXPECT_NE(r.out.find("placed on \"top\" of #1 \"block\": found by name"), std::string::npos)
>       << r.out;
>   EXPECT_NE(r.out.find("#1 \"hole axis\", axis: 0 0 0 0 0 1"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("surfaces: 9, 9 in a feature, 0 unrecognised"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("references: 1, 1 by name, 0 waiting, 0 missing, 0 not found"),
>             std::string::npos)
>       << r.out;
>
>   // The same as JSON.
>   r = run({"features", shape("block_with_hole_feature.shape.json"), "--json"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_NE(r.out.find("\"id\": 2, \"name\": \"H1\", \"kind\": \"hole\", \"state\": \"ok\""),
>             std::string::npos)
>       << r.out;
>   EXPECT_NE(r.out.find("\"surfaces\": {\"total\": 9, \"in_features\": 9, \"unrecognised\": []}"),
>             std::string::npos)
>       << r.out;
>   EXPECT_NE(r.out.find("\"references\": {\"total\": 1, \"by_name\": 1, \"waiting\": 0, "
>                        "\"missing\": 0, \"not_found\": 0}"),
>             std::string::npos)
>       << r.out;
>
>   // A shape without features, and an imported model: no features, and every surface is listed
>   // as unrecognised. That is no error.
>   r = run({"features", shape("block_with_hole.shape.json")});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_NE(r.out.find("0 features"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("surfaces: 9, 0 in a feature, 9 unrecognised"), std::string::npos) << r.out;
>   r = run({"features", data("box.stp")});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_NE(r.out.find("surfaces: 6, 0 in a feature, 6 unrecognised"), std::string::npos) << r.out;
> }
>
> // An edit from the command line: a parameter is set by a command before the field is built. The
> // hole that is too wide (criterion 26) says what happened, where, and what to do.
> TEST(Cli, FeaturesSaysWhatAnEditDidToAFeature) {
>   const std::string file = shape("block_with_hole_feature.shape.json");
>   Ran r = run({"features", file, "--set", "hole_diameter=20"});
>   EXPECT_EQ(r.code, 0) << r.err << r.out;
>   EXPECT_NE(r.out.find("parameter \"hole_diameter\": 10 -> 20"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("#2 \"H1\", hole: ok"), std::string::npos) << r.out;
>
>   r = run({"features", file, "--set", "hole_diameter=35"});
>   EXPECT_EQ(r.code, 2) << "a feature that is no longer what it was declared as";
>   EXPECT_NE(r.out.find("#2 \"H1\", hole: changed"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("no longer goes all the way round"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("where    face 0 of cylinder #2 \"drill\""), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("remedy   "), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("#1 \"block\", base: ok"), std::string::npos) << r.out;
>
>   // The edit is the same for probe: in the middle of the wider hole the wall is 10 away.
>   r = run({"probe", file, "0", "0", "0", "--set", "hole_diameter=20"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_NE(r.out.find("value        10 mm, outside"), std::string::npos) << r.out;
>   // And the answer names the feature and its face.
>   EXPECT_NE(r.out.find("feature      #2 \"H1\", hole, face \"wall\""), std::string::npos) << r.out;
>   r = run({"probe", file, "25", "0", "0", "--json"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_NE(r.out.find("\"feature\": {\"id\": 1, \"name\": \"block\", \"kind\": \"base\", "
>                        "\"role\": \"\", \"number\": 0}"),
>             std::string::npos)
>       << r.out;
>
>   // What cannot be set is refused, and nothing is reported for a shape that was not asked for.
>   const struct {
>     std::vector<std::string> args;
>     const char* why;
>   } refused[] = {
>       {{"features", file, "--set", "width=3"}, "no parameter \"width\""},
>       {{"features", file, "--set", "hole_diameter"}, "name=value"},
>       {{"features", file, "--set", "hole_diameter=wide"}, "is not a number"},
>       {{"features", file, "--set"}, "name=value"},
>       {{"features", data("box.stp"), "--set", "hole_diameter=3"}, "not a shape file"},
>       {{"probe", file, "0", "0", "0", "--set", "width=3"}, "no parameter \"width\""},
>       {{"features"}, "no file given"},
>       {{"features", file, "--colour"}, "unexpected \"--colour\""},
>   };
>   for (const auto& c : refused) {
>     r = run(c.args);
>     EXPECT_EQ(r.code, 1) << c.why;
>     EXPECT_TRUE(r.out.empty()) << r.out;
>     EXPECT_NE(r.err.find(c.why), std::string::npos) << r.err;
>   }
> }
>
> TEST(Cli, ViewWritesOnePagePerModelAndAnIndex) {
>   const fs::path dir = fresh_folder("view");
>   // Two files of one name, from two folders, must not write over each other.
>   const fs::path copy = fresh_folder("copy") / "box.stp";
>   fs::create_directories(copy.parent_path());
>   fs::copy_file(data("bracket.stp"), copy);
>
>   const Ran r = run({"view", data("box.stp"), copy.string(), data("box_missing_face.stp"),
>                      data("no_such_file.stp"), "--out", dir.string()});
>   EXPECT_EQ(r.code, 1) << "one file could not be read";
>   EXPECT_NE(r.out.find("box.stp: loaded -> "), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("(12 edges, 0 not drawn, 15 slices, 0 errors, 0 warnings)"),
>             std::string::npos)
>       << r.out;
>   EXPECT_NE(r.out.find("box_missing_face.stp: partly -> "), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("no_such_file.stp: failed: cannot open"), std::string::npos) << r.out;
>
>   ASSERT_TRUE(fs::exists(dir / "box.stp.html"));
>   ASSERT_TRUE(fs::exists(dir / "box.stp-2.html"));
>   ASSERT_TRUE(fs::exists(dir / "box_missing_face.stp.html"));
>   ASSERT_TRUE(fs::exists(dir / "index.html"));
>   EXPECT_NE(read_file(dir / "box.stp.html").find("\"faces\": 6,"), std::string::npos);
>   EXPECT_NE(read_file(dir / "box.stp-2.html").find("\"faces\": 13,"), std::string::npos);
>
>   const std::string index = read_file(dir / "index.html");
>   EXPECT_NE(index.find("<a href=\"box.stp.html\">box.stp</a>"), std::string::npos) << index;
>   EXPECT_NE(index.find("<a href=\"box.stp-2.html\">box.stp</a>"), std::string::npos);
>   EXPECT_NE(index.find("class=\"partly\""), std::string::npos);
>   EXPECT_NE(index.find("class=\"failed\""), std::string::npos);
>   EXPECT_NE(index.find("cannot open"), std::string::npos);
>
>   // One model: a page and no index.
>   const fs::path single = fresh_folder("single");
>   const Ran one = run({"view", data("box_missing_face.stp"), "--out", single.string()});
>   EXPECT_EQ(one.code, 2) << "the model has errors";
>   EXPECT_TRUE(fs::exists(single / "box_missing_face.stp.html"));
>   EXPECT_FALSE(fs::exists(single / "index.html"));
> }
>
> TEST(Cli, ViewCallsAFileWithoutASolidNoSolidAndNotFailed) {
>   // A file that is read in good order and holds no solid: one line and nothing else.
>   const fs::path in = fresh_folder("no_solid_in");
>   fs::create_directories(in);
>   const fs::path file = in / "line_only.stp";
>   {
>     std::ofstream stream(file, std::ios::binary);
>     stream << "ISO-10303-21;\nHEADER;\nFILE_DESCRIPTION((''),'2;1');\n"
>               "FILE_NAME('line_only.stp','2026-12-04T00:00:00',(''),(''),'','','');\n"
>               "FILE_SCHEMA(('AUTOMOTIVE_DESIGN { 1 0 10303 214 1 1 1 1 }'));\nENDSEC;\nDATA;\n"
>               "#1=CARTESIAN_POINT('',(0.,0.,0.));\n#2=DIRECTION('',(1.,0.,0.));\n"
>               "#3=VECTOR('',#2,10.);\n#4=LINE('',#1,#3);\nENDSEC;\nEND-ISO-10303-21;\n";
>   }
>   const fs::path dir = fresh_folder("no_solid");
>   const Ran r = run({"view", file.string(), data("box.stp"), "--out", dir.string()});
>   EXPECT_EQ(r.code, 1) << "no solid was read";
>   // Nothing went wrong in reading it, so it is not called a failure.
>   EXPECT_NE(r.out.find("line_only.stp: no solid -> "), std::string::npos) << r.out;
>   EXPECT_EQ(r.out.find("failed"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("(0 edges, 0 not drawn, 0 slices, 0 errors, 0 warnings)"), std::string::npos)
>       << r.out;
>
>   const std::string index = read_file(dir / "index.html");
>   EXPECT_NE(index.find("<td class=\"nosolid\">no solid</td>"), std::string::npos) << index;
>   EXPECT_NE(index.find("no solid was read"), std::string::npos) << index;
>   // It keeps the colour of "failed".
>   EXPECT_NE(index.find(".failed,.nosolid{color:#ff6b6b}"), std::string::npos) << index;
> }
>
> // ------------------------------------------------------------------------------ slices
> // Base64 text as bytes: the reverse of what the page's data is written with.
> std::vector<unsigned char> unbase64(std::string_view text) {
>   std::vector<unsigned char> out;
>   std::uint32_t held = 0;
>   int bits = 0;
>   for (const char c : text) {
>     int v = -1;
>     if (c >= 'A' && c <= 'Z') v = c - 'A';
>     if (c >= 'a' && c <= 'z') v = c - 'a' + 26;
>     if (c >= '0' && c <= '9') v = c - '0' + 52;
>     if (c == '+') v = 62;
>     if (c == '/') v = 63;
>     if (v < 0) continue;  // the padding
>     held = (held << 6) | static_cast<std::uint32_t>(v);
>     bits += 6;
>     if (bits >= 8) {
>       bits -= 8;
>       out.push_back(static_cast<unsigned char>((held >> bits) & 0xff));
>     }
>   }
>   return out;
> }
> // The text of the next `"key": "..."` at or after `from`, which moves past it.
> std::string_view next_text(std::string_view json, std::string_view key, std::size_t& from) {
>   const std::string mark = "\"" + std::string(key) + "\": \"";
>   const std::size_t at = json.find(mark, from);
>   if (at == std::string_view::npos) return {};
>   const std::size_t begin = at + mark.size();
>   const std::size_t end = json.find('"', begin);
>   from = end;
>   return json.substr(begin, end - begin);
> }
> template <typename T>
> T number_at(const std::vector<unsigned char>& bytes, std::size_t index) {
>   T out{};
>   std::memcpy(&out, bytes.data() + index * sizeof(T), sizeof(T));  // tests run on x86-64
>   return out;
> }
>
> struct Loaded {
>   std::unique_ptr<fg::api::Engine> engine;
>   std::shared_ptr<const fg::api::Scene> scene;
> };
> Loaded load_path(const std::string& path, unsigned threads = 3, bool gpu = false) {
>   Loaded out;
>   fg::api::EngineConfig config;
>   config.threads = threads;
>   config.gpu = gpu;
>   out.engine = fg::api::Engine::create(config);
>   const auto job = out.engine->load_file(path);
>   EXPECT_EQ(job->wait(), fg::api::JobState::Succeeded) << job->failure();
>   out.scene = job->scene();
>   return out;
> }
> Loaded load(const std::string& file, unsigned threads = 3) {
>   return load_path(data(file), threads);
> }
>
> // The planes cut the box of the field across each axis and reach beyond it on every side.
> TEST(Slices, ThePlanesCutAcrossEachAxisAndReachBeyondTheModel) {
>   const Loaded m = load("assembly_nauo.stp");
>   ASSERT_NE(m.scene->program, nullptr);
>   const fg::Box3 box = m.scene->program->bounds;
>   const fg::cli::Slices slices = fg::cli::plan_slices(*m.scene, 4, 61);
>   EXPECT_TRUE(slices.note.empty());
>   ASSERT_EQ(slices.list.size(), 12u);
>   for (std::size_t k = 0; k < slices.list.size(); ++k) {
>     const fg::cli::Slice& s = slices.list[k];
>     const int a = static_cast<int>(k / 4);
>     EXPECT_EQ(s.axis, "xyz"[a]);
>     const double lo = a == 0 ? box.lo.x : a == 1 ? box.lo.y : box.lo.z;
>     const double hi = a == 0 ? box.hi.x : a == 1 ? box.hi.y : box.hi.z;
>     EXPECT_GT(s.at, lo);
>     EXPECT_LT(s.at, hi);
>     if (k % 4 != 0) EXPECT_GT(s.at, slices.list[k - 1].at);
>     EXPECT_EQ(std::max(s.request.nx, s.request.ny), 61u);
>     EXPECT_GE(std::min(s.request.nx, s.request.ny), 2u);
>     // Square cells, within the rounding of the counts.
>     const double dx = s.request.width / (s.request.nx - 1);
>     const double dy = s.request.height / (s.request.ny - 1);
>     EXPECT_NEAR(dx / dy, 1.0, 0.2);
>     const std::vector<fg::Vec3> points = fg::query::slice_points(s.request);
>     ASSERT_EQ(points.size(), std::size_t{s.request.nx} * s.request.ny);
>     fg::Vec3 least = points.front();
>     fg::Vec3 most = points.front();
>     for (const fg::Vec3& p : points) {
>       least = {std::min(least.x, p.x), std::min(least.y, p.y), std::min(least.z, p.z)};
>       most = {std::max(most.x, p.x), std::max(most.y, p.y), std::max(most.z, p.z)};
>     }
>     // On the plane, and beyond the box along the other two axes.
>     const double least_a = a == 0 ? least.x : a == 1 ? least.y : least.z;
>     const double most_a = a == 0 ? most.x : a == 1 ? most.y : most.z;
>     EXPECT_EQ(least_a, s.at);
>     EXPECT_EQ(most_a, s.at);
>     if (a != 0) EXPECT_TRUE(least.x < box.lo.x && most.x > box.hi.x);
>     if (a != 1) EXPECT_TRUE(least.y < box.lo.y && most.y > box.hi.y);
>     if (a != 2) EXPECT_TRUE(least.z < box.lo.z && most.z > box.hi.z);
>   }
> }
>
> // What the picture shows is what the probe says: every sample of every slice is the probe at
> // its point, bit for bit, and the page carries those very bits. The same holds for a shape file,
> // which has no imported solid at all.
> TEST(Slices, EverySampleIsTheProbeAtItsPointAndThePageCarriesItsBits) {
>   for (const std::string& file :
>        {data("assembly_nauo.stp"), data("bracket_bspline.stp"), shape("block_with_hole.shape.json"),
>         shape("one_of_everything.shape.json")}) {
>     SCOPED_TRACE(file);
>     const Loaded m = load_path(file);
>     ASSERT_NE(m.scene->program, nullptr);
>     fg::cli::Slices slices = fg::cli::plan_slices(*m.scene, 3, 41);
>     ASSERT_EQ(slices.list.size(), 9u);
>     std::string why;
>     ASSERT_TRUE(fg::cli::evaluate_slices(*m.engine, m.scene, slices, why)) << why;
>     const std::string json = fg::cli::view_slices_json(*m.scene, slices);
>     EXPECT_EQ(count(json, "\"axis\": "), 9u);
>
>     std::size_t from = 0;
>     std::size_t samples = 0;
>     std::size_t named = 0;
>     for (const fg::cli::Slice& s : slices.list) {
>       const std::vector<fg::Vec3> points = fg::query::slice_points(s.request);
>       ASSERT_EQ(s.samples.size(), points.size());
>       const std::vector<unsigned char> value = unbase64(next_text(json, "value", from));
>       const std::vector<unsigned char> bound = unbase64(next_text(json, "bound", from));
>       const std::vector<unsigned char> patch = unbase64(next_text(json, "patch", from));
>       const std::vector<unsigned char> status = unbase64(next_text(json, "status", from));
>       ASSERT_EQ(value.size(), points.size() * 8);
>       ASSERT_EQ(bound.size(), points.size() * 4);
>       ASSERT_EQ(patch.size(), points.size() * 4);
>       ASSERT_EQ(status.size(), points.size());
>       for (std::size_t k = 0; k < points.size(); ++k) {
>         fg::eval::Sample probe = fg::query::probe(*m.scene->program, points[k]);
>         if (probe.status != fg::eval::Status::Certified) {
>           probe = fg::query::probe(*m.scene->field(), points[k]);  // a design: its faces answer
>         }
>         ASSERT_EQ(s.samples[k], probe) << "slice " << s.axis << " at " << s.at << ", point " << k;
>         const double stored = number_at<double>(value, k);
>         ASSERT_EQ(std::memcmp(&stored, &probe.value, sizeof stored), 0);
>         const float stored_bound = number_at<float>(bound, k);
>         ASSERT_GE(static_cast<double>(stored_bound), probe.error_bound);
>         ASSERT_EQ(status[k], static_cast<unsigned char>(probe.status));
>         named += number_at<std::uint32_t>(patch, k) != 0 ? 1 : 0;
>         ++samples;
>       }
>     }
>     EXPECT_EQ(named, samples) << "every sample names a surface of the table";
>     std::cout << "[ slices   ] " << fs::path(file).filename().string() << ": " << samples
>               << " samples in 9 slices, each equal to its probe; " << json.size()
>               << " bytes in the page\n";
>   }
> }
>
> // cylinder_swept.stp with its surface of revolution turned into a kind that is not read, so that
> // nothing says how far the face reaches.
> std::string without_a_box(const fs::path& dir) {
>   std::string text = read_file(data("cylinder_swept.stp"));
>   const std::string kind = "SURFACE_OF_REVOLUTION";
>   text.replace(text.find(kind), kind.size(), "OFFSET_SURFACE");
>   fs::create_directories(dir);
>   const fs::path path = dir / "without_a_box.stp";
>   std::ofstream(path, std::ios::binary) << text;
>   return path.string();
> }
>
> TEST(Slices, AModelWithoutAFieldOrWithoutABoxHasNoneAndSaysWhy) {
>   const fs::path dir = fresh_folder("no_box");
>   const Loaded swept = load_path(without_a_box(dir));
>   fg::cli::Slices slices = fg::cli::plan_slices(*swept.scene, 5, 81);
>   EXPECT_TRUE(slices.list.empty());
>   EXPECT_NE(slices.note.find("no box"), std::string::npos) << slices.note;
>   std::string json = fg::cli::view_slices_json(*swept.scene, slices);
>   EXPECT_NE(json.find("no box"), std::string::npos);
>   EXPECT_NE(json.find("face_set.unbounded"), std::string::npos) << "the page says why";
>
>   const Loaded empty = load("box_truncated.stp");
>   slices = fg::cli::plan_slices(*empty.scene, 5, 81);
>   EXPECT_TRUE(slices.list.empty());
>   EXPECT_NE(slices.note.find("no field"), std::string::npos) << slices.note;
>
>   const Loaded box = load("box.stp");
>   slices = fg::cli::plan_slices(*box.scene, 0, 81);
>   EXPECT_TRUE(slices.list.empty());
>   EXPECT_FALSE(slices.note.empty());
>   fs::remove_all(dir);
> }
>
> TEST(Cli, ViewTakesTheNumberOfSlices) {
>   const fs::path dir = fresh_folder("slices");
>   Ran r = run({"view", data("box.stp"), "--out", dir.string(), "--slices", "2"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_NE(r.out.find("6 slices"), std::string::npos) << r.out;
>   const std::string page = read_file(dir / "box.stp.html");
>   EXPECT_EQ(count(page, "\"axis\": "), 6u);
>   EXPECT_EQ(page.find("FG_SLICES"), std::string::npos);
>   // The page draws a distance plainly only where the engine certified one (DECISIONS F18). Where
>   // only the side is known it draws the side, chequered, and grey where not even that (V7).
>   EXPECT_NE(page.find("the distance is only a lower bound"), std::string::npos);
>   EXPECT_NE(page.find("not certified, and the side is not known either"), std::string::npos);
>
>   r = run({"view", data("box.stp"), "--out", dir.string(), "--slices", "0"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_NE(r.out.find("box.stp: loaded"), std::string::npos) << r.out;
>   for (const char* bad : {"many", "-1", "26", "2.5"}) {
>     r = run({"view", data("box.stp"), "--out", dir.string(), "--slices", bad});
>     EXPECT_EQ(r.code, 1) << bad;
>     EXPECT_NE(r.err.find("--slices"), std::string::npos) << r.err;
>   }
>   // A solid that the field cannot bound is drawn, and the line says what is missing.
>   r = run({"view", without_a_box(dir), "--out", dir.string()});
>   EXPECT_NE(r.out.find("no slices: "), std::string::npos) << r.out;
>   fs::remove_all(dir);
> }
>
> // A shape file is drawn as a shaded surface (docs/specs/P2.md, criterion 39). The page holds the
> // very triangles that the engine made, and says what they are for.
> TEST(Cli, ViewDrawsTheSurfaceOfAShapeFile) {
>   const fs::path dir = fresh_folder("surface");
>   const std::string file = shape("block_with_hole.shape.json");
>   Ran r = run({"view", file, "--out", dir.string(), "--slices", "1"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   const Loaded m = load_path(file, 3, true);  // as the command does
>   const auto job = m.engine->surface(m.scene);
>   ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>   const fg::mesh::Surface& s = job->surface();
>   ASSERT_FALSE(s.triangles.empty());
>   EXPECT_NE(r.out.find(std::to_string(s.triangles.size() / 3) + " triangles"), std::string::npos)
>       << r.out;
>
>   const std::string page = read_file(dir / "block_with_hole.shape.json.html");
>   std::size_t from = page.find("\"surface\": {");
>   ASSERT_NE(from, std::string::npos);
>   const std::vector<unsigned char> points = unbase64(next_text(page, "points", from));
>   const std::vector<unsigned char> normals = unbase64(next_text(page, "normals", from));
>   const std::vector<unsigned char> faces = unbase64(next_text(page, "faces", from));
>   const std::vector<unsigned char> triangles = unbase64(next_text(page, "triangles", from));
>   ASSERT_EQ(points.size(), s.points.size() * 12);
>   ASSERT_EQ(normals.size(), s.points.size() * 4);
>   ASSERT_EQ(faces.size(), s.points.size() * 4);
>   ASSERT_EQ(triangles.size(), s.triangles.size() * 4);
>   for (std::size_t i = 0; i < s.points.size(); ++i) {
>     ASSERT_EQ(number_at<float>(points, 3 * i), static_cast<float>(s.points[i].x));
>     ASSERT_EQ(number_at<float>(points, 3 * i + 2), static_cast<float>(s.points[i].z));
>     ASSERT_NEAR(number_at<signed char>(normals, 4 * i) / 127.0, s.normals[i].x, 0.005);
>     ASSERT_NE(number_at<std::uint32_t>(faces, i), 0u) << "every corner names its face";
>   }
>   for (std::size_t i = 0; i < s.triangles.size(); ++i) {
>     ASSERT_EQ(number_at<std::uint32_t>(triangles, i), s.triangles[i]);
>   }
>   EXPECT_NE(page.find("Shaded surface: for display only"), std::string::npos);
>
>   // A STEP file gets one only when asked.
>   r = run({"view", data("box.stp"), "--out", dir.string(), "--slices", "0"});
>   EXPECT_EQ(r.out.find("triangles"), std::string::npos) << r.out;
>   r = run(
>       {"view", data("box.stp"), "--out", dir.string(), "--slices", "0", "--surface", "--no-gpu"});
>   // Asked not to use the graphics card, the line says so (viewer fixes, item 3).
>   EXPECT_NE(r.out.find(" triangles on the processor (GPU: the engine was started without the "
>                        "graphics card), "),
>             std::string::npos)
>       << r.out;
>   r = run({"view", data("box.stp"), "--out", dir.string(), "--slices", "0", "--surface"});
>   EXPECT_NE(r.out.find(" triangles on the "), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("triangles"), std::string::npos) << r.out;
>   EXPECT_EQ(r.code, 0) << r.out;
>   fs::remove_all(dir);
> }
>
> TEST(View, ThePageHoldsTheReportAndTheEdges) {
>   std::string bytes = read_file(data("box_bspline.stp"));
>   const fg::io::ImportResult r = fg::step::read(bytes, "box_bspline.stp", fg::null_job_context());
>   const fg::io::ModelExtent extent = fg::io::measure(r);
>   fg::cli::ViewStats stats;
>   const std::string page = fg::cli::view_page(r, extent, stats);
>
>   EXPECT_EQ(stats.edges, 12u);
>   EXPECT_EQ(stats.edges_not_drawn, 0u);
>   EXPECT_EQ(stats.instances, 1u);
>   EXPECT_TRUE(stats.instances_complete);
>   EXPECT_GT(stats.segments, 12u) << "the two B-spline edges are drawn as more than one piece";
>   // A four-thousandth of the box's diagonal.
>   const fg::Vec3 size = extent.total.max - extent.total.min;
>   EXPECT_DOUBLE_EQ(stats.chord_tolerance, fg::norm(size) / 4000.0);
>
>   EXPECT_EQ(page.rfind("<!doctype html>", 0), 0u);
>   EXPECT_NE(page.find("<title>box_bspline.stp"), std::string::npos);
>   for (const char* mark : {"FG_TITLE", "FG_REPORT", "FG_MODEL", "FG_SLICES"}) {
>     EXPECT_EQ(page.find(mark), std::string::npos) << mark << " was not filled in";
>   }
>   // The report in the page is the report of `fg inspect --json`.
>   std::string report = fg::io::report_json(r, extent);
>   EXPECT_NE(page.find(report), std::string::npos);
>   EXPECT_NE(page.find(fg::cli::view_model_json(r, extent, stats)), std::string::npos);
>   // Offline: the page loads nothing.
>   for (const char* loads : {"http://", "https://", " src=", "@import", "url("}) {
>     EXPECT_EQ(page.find(loads), std::string::npos) << loads;
>   }
> }
>
> TEST(View, ThePageHoldsTheFingerprintOfEverySolid) {
>   for (const char* file : {"box.stp", "box_missing_face.stp"}) {
>     const fg::io::ImportResult r =
>         fg::step::read(read_file(data(file)), file, fg::null_job_context());
>     ASSERT_EQ(r.parts.size(), 1u);
>     const fg::brep::Fingerprint print = fg::brep::fingerprint(r.parts[0].model, 0);
>     fg::cli::ViewStats stats;
>     const std::string page = fg::cli::view_page(r, fg::io::measure(r), stats);
>     EXPECT_EQ(count(page, "{\"code\": \"" + print.code + "\""), 1u) << file;
>     EXPECT_EQ(print.complete, std::string(file) == "box.stp");
>   }
> }
>
> TEST(View, AnEdgeThatCannotBeDrawnIsListedAndNotLeftOut) {
>   std::string bytes = read_file(data("box_bspline.stp"));
>   // The spline's degree is made one that is not drawn (more than 32).
>   const std::string from = "B_SPLINE_CURVE_WITH_KNOTS('',1,(";
>   const std::size_t at = bytes.find(from);
>   ASSERT_NE(at, std::string::npos);
>   bytes.replace(at, from.size(), "B_SPLINE_CURVE_WITH_KNOTS('',40,(");
>   const fg::io::ImportResult r = fg::step::read(bytes, "edited.stp", fg::null_job_context());
>   ASSERT_EQ(r.parts.size(), 1u);
>   const fg::io::ModelExtent extent = fg::io::measure(r);
>   fg::cli::ViewStats stats;
>   const std::string model = fg::cli::view_model_json(r, extent, stats);
>   EXPECT_EQ(stats.edges, 12u);
>   EXPECT_EQ(stats.edges_not_drawn, 1u);
>   EXPECT_EQ(count(model, "\"drawn\": false"), 1u);
>   EXPECT_EQ(count(model, "\"drawn\": true"), 11u);
>   EXPECT_EQ(extent.total.edges_not_measured, 1u);
> }
>
> TEST(View, NamesFromAFileCannotBreakThePage) {
>   std::string bytes = read_file(data("box.stp"));
>   const std::string hostile = "</script><script>alert(1)</script><!--";
>   // Every name in the file becomes the hostile text: the product, the solid, the shape.
>   std::size_t replaced = 0;
>   for (std::size_t at = bytes.find("'box'"); at != std::string::npos;
>        at = bytes.find("'box'", at + hostile.size())) {
>     bytes.replace(at + 1, 3, hostile);
>     ++replaced;
>   }
>   ASSERT_GT(replaced, 0u);
>   const fg::io::ImportResult r = fg::step::read(bytes, hostile + ".stp", fg::null_job_context());
>   ASSERT_EQ(r.parts.size(), 1u);
>   const fg::io::ModelExtent extent = fg::io::measure(r);
>   fg::cli::ViewStats stats;
>   const std::string page = fg::cli::view_page(r, extent, stats);
>   ASSERT_NE(page.find("alert(1)"), std::string::npos) << "the names are in the page";
>
>   const fg::io::ImportResult plain_result =
>       fg::step::read(read_file(data("box.stp")), "box.stp", fg::null_job_context());
>   const std::string plain = fg::cli::view_page(plain_result, fg::io::measure(plain_result), stats);
>   for (const char* tag : {"</script", "<script", "<!--", "</title"}) {
>     EXPECT_EQ(count(page, tag), count(plain, tag)) << tag;
>   }
> }
>
> TEST(Cli, SimulateTriesAToolInVersionsOfADesign) {
>   const fs::path dir = fresh_folder("simulate");
>   fs::create_directories(dir);
>   fs::copy_file(shape("block_with_hole.shape.json"), dir / "part.json");
>   fs::copy_file(data("box.stp"), dir / "vise.stp");
>   const auto setup = [&](const std::string& text) {
>     std::ofstream(dir / "setup.json", std::ios::binary) << text;
>     return (dir / "setup.json").string();
>   };
>   // Down the hole, which is 10, 8 and 5 mm wide: a tool of 6 mm has 2 mm and 1 mm left, and cuts
>   // 0.5 mm into the last one. The box is 40 mm by 30.5 mm by 12.7 mm, and it stands under the part.
>   const std::string rest =
>       "\"around\": [{\"file\": \"vise.stp\", \"at\": [-20, -15, -30]}],"
>       "\"tool\": {\"radius\": 3, \"length\": 40, \"holder_radius\": 10, \"holder_length\": 30},"
>       "\"motions\": [[[0, 0, 20], [0, 0, -5]], [[0, 0, 30], [10, 0, 30, 1, 0, 1]]],"
>       "\"margin\": 0.5, \"sizes\": {\"hole_diameter\": [10, 8, 5]}}";
>   const std::string good = setup("{\"part\": \"part.json\", " + rest);
>   Ran r = run({"simulate", good, "--no-gpu"});
>   EXPECT_EQ(r.code, 3) << r.err;
>   EXPECT_EQ(count(r.out, "clear, at least"), 5u) << r.out;
>   EXPECT_EQ(count(r.out, "cuts in at"), 1u) << r.out;
>   EXPECT_NE(r.out.find("0.5000 mm deep"), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("5 of 6 motions are clear"), std::string::npos) << r.out;
>
>   r = run({"simulate", good, "--no-gpu", "--json"});
>   EXPECT_EQ(r.code, 3) << r.err;
>   fg::JsonValue v;
>   fg::JsonError bad;
>   ASSERT_TRUE(fg::parse_json(r.out, v, bad)) << bad.message;
>   const double beyond = v.get("shank_may_be_larger_by")->number;
>   ASSERT_EQ(v.get("versions")->items.size(), 3u);
>   const double left[] = {2.0, 1.0, -0.5};
>   for (std::size_t i = 0; i < 3; ++i) {
>     const fg::JsonValue& m = v.get("versions")->items[i].get("motions")->items.at(0);
>     EXPECT_NEAR(m.get("clearance")->number, left[i], 1e-3);
>     EXPECT_LE(m.get("at_least")->number, left[i] - beyond + 1e-6);
>     EXPECT_NEAR(m.get("at_least")->number, left[i] - beyond, 1e-2);
>     EXPECT_EQ(m.get("near")->text, "the part");
>   }
>   EXPECT_LT(beyond, 0.101);
>
>   // Without a GPU and with one, the same numbers.
>   const Ran on_gpu = run({"simulate", good, "--json"});
>   EXPECT_EQ(on_gpu.out.substr(on_gpu.out.find("\"shank_may")),
>             r.out.substr(r.out.find("\"shank_may")));
>
>   EXPECT_EQ(run({"simulate"}).code, 1);
>   EXPECT_EQ(run({"simulate", (dir / "none.json").string()}).code, 1);
>   r = run({"simulate", setup("{\"part\": \"none.json\", " + rest), "--no-gpu"});
>   EXPECT_EQ(r.code, 1) << r.out;
>   r = run({"simulate", setup("{\"prat\": \"part.json\", " + rest), "--no-gpu"});
>   EXPECT_EQ(r.code, 1) << r.out;
>   EXPECT_NE(r.err.find("prat"), std::string::npos) << r.err;
> }
>
> // ------------------------------------------------------------------------------------------
> // Phase 1.5 on the command line (docs/specs/PHASE_1_5.md).
>
> fg::JsonValue parsed(const std::string& text) {
>   fg::JsonValue v;
>   fg::JsonError bad;
>   EXPECT_TRUE(fg::parse_json(text, v, bad)) << bad.message << "\n" << text.substr(0, 300);
>   return v;
> }
>
> // Mark 111: `fg probe --curvature` gives the two curvatures the API gives.
> TEST(Cli, ProbeGivesTheTwoCurvaturesOfTheSurface) {
>   // On the wall of the hole of radius 3 at (12, 12) of the plate.
>   Ran r = run({"probe", data("plate_features.stp"), "15", "12", "5", "--curvature", "--json"});
>   ASSERT_EQ(r.code, 0) << r.err;
>   const fg::JsonValue v = parsed(r.out);
>   const fg::JsonValue* c = v.get("curvature");
>   ASSERT_NE(c, nullptr);
>   const auto engine = fg::api::Engine::create();
>   const auto job = engine->load_file(data("plate_features.stp"));
>   ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>   fg::JsonWriter w;
>   fg::api::write_json(fg::api::curvature(*job->scene(), {15.0, 12.0, 5.0}), w);
>   const fg::JsonValue own = parsed(w.take());
>   ASSERT_TRUE(c->get("found")->flag);
>   for (const char* number : {"k1", "k2"}) {
>     EXPECT_EQ(std::bit_cast<std::uint64_t>(c->get(number)->number),
>               std::bit_cast<std::uint64_t>(own.get(number)->number))
>         << number;
>   }
>   EXPECT_EQ(c->get("by")->text, own.get("by")->text);
>   EXPECT_EQ(c->get("by")->text, "closed form");
>   EXPECT_EQ(c->get("face")->text, own.get("face")->text);
>   const double k1 = std::abs(c->get("k1")->number);
>   const double k2 = std::abs(c->get("k2")->number);
>   EXPECT_NEAR(std::max(k1, k2), 1.0 / 3.0, 1e-12);
>   EXPECT_EQ(std::min(k1, k2), 0.0);
>   // In words too. And it is for one point only.
>   r = run({"probe", data("plate_features.stp"), "15", "12", "5", "--curvature"});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_NE(r.out.find("curvature  k1"), std::string::npos) << r.out;
>   const fs::path dir = fresh_folder("curvature");
>   fs::create_directories(dir);
>   std::ofstream(dir / "points.txt") << "1 2 3\n4 5 6\n";
>   r = run({"probe", data("plate_features.stp"), "--points", (dir / "points.txt").string(),
>            "--curvature"});
>   EXPECT_EQ(r.code, 1);
> }
>
> // Mark 117: `fg dfm` prints the API's own answer, and its exit code says whether it found
> // something.
> TEST(Cli, DfmAsksTheFourQuestionsAboutMakingAPart) {
>   const auto engine = fg::api::Engine::create();
>   const auto job = engine->load_file(data("plate_features.stp"));
>   const auto other = engine->load_file(data("box.stp"));
>   ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>   ASSERT_EQ(other->wait(), fg::api::JobState::Succeeded);
>   struct Case {
>     std::vector<std::string> args;
>     fg::api::DfmRequest asked;
>   };
>   std::vector<Case> cases(5);
>   cases[0].args = {"walls", "--under", "4.5"};
>   cases[0].asked.check = fg::api::DfmCheck::Walls;
>   cases[0].asked.under = 4.5;
>   cases[1].args = {"walls", "--under", "0.5"};
>   cases[1].asked.check = fg::api::DfmCheck::Walls;
>   cases[1].asked.under = 0.5;
>   cases[2].args = {"corners", "--tool-radius", "3.2"};
>   cases[2].asked.check = fg::api::DfmCheck::Corners;
>   cases[2].asked.tool_radius = 3.2;
>   cases[3].args = {"reach", "--way", "0", "0", "1"};
>   cases[3].asked.check = fg::api::DfmCheck::Reach;
>   cases[4].args = {"clearance", "--against", data("box.stp")};
>   cases[4].asked.check = fg::api::DfmCheck::Clearance;
>   cases[4].asked.other = other->scene();
>   for (Case& c : cases) {
>     std::vector<std::string> args = {"dfm", data("plate_features.stp")};
>     args.insert(args.end(), c.args.begin(), c.args.end());
>     if (c.asked.check != fg::api::DfmCheck::Clearance) {
>       // Coarser than the default, to keep the test short.
>       args.insert(args.end(), {"--spacing", "1.5"});
>       c.asked.spacing = 1.5;
>     }
>     const Ran words = run(args);
>     args.push_back("--json");
>     const Ran r = run(args);
>     const fg::api::DfmReport report =
>         fg::api::dfm(*job->scene(), c.asked, 1, fg::null_job_context());
>     fg::JsonWriter w;
>     fg::api::write_json(report, w);
>     EXPECT_EQ(r.out, w.take()) << c.args[0];
>     bool found = false;
>     switch (c.asked.check) {
>       case fg::api::DfmCheck::Walls:
>         found = !report.walls.thin.empty();
>         break;
>       case fg::api::DfmCheck::Corners:
>         found = report.corners.refused != 0;
>         break;
>       case fg::api::DfmCheck::Reach:
>         found = report.reach.unreached != 0;
>         break;
>       case fg::api::DfmCheck::Clearance:
>         found = report.clearance.relation != fg::dfm::Relation::Apart;
>         break;
>     }
>     EXPECT_EQ(r.code, found ? 2 : 0) << c.args[0] << " " << r.err;
>     EXPECT_EQ(words.code, r.code);
>     EXPECT_FALSE(words.out.empty());
>     std::cout << "[ measured ] fg dfm plate_features.stp";
>     for (const std::string& a : c.args) std::cout << " " << (a.size() > 40 ? "box.stp" : a);
>     std::cout << ": exit " << r.code << ", the API's own text\n";
>   }
>   // The plate is 10 thick and its blind hole leaves 4: a wall under 4.5 is found, none under 0.5.
>   EXPECT_EQ(
>       run({"dfm", data("plate_features.stp"), "walls", "--under", "4.5", "--spacing", "1.5"}).code,
>       2);
>   EXPECT_EQ(
>       run({"dfm", data("plate_features.stp"), "walls", "--under", "0.5", "--spacing", "1.5"}).code,
>       0);
>   // The box stands in the plate: they cut each other.
>   const Ran cut =
>       run({"dfm", data("plate_features.stp"), "clearance", "--against", data("box.stp")});
>   EXPECT_EQ(cut.code, 2);
>   EXPECT_NE(cut.out.find("cutting"), std::string::npos) << cut.out;
>   for (const std::vector<std::string>& bad :
>        {std::vector<std::string>{"dfm"},
>         {"dfm", data("plate_features.stp")},
>         {"dfm", data("plate_features.stp"), "strength"},
>         {"dfm", data("plate_features.stp"), "walls"},
>         {"dfm", data("plate_features.stp"), "corners"},
>         {"dfm", data("plate_features.stp"), "clearance"},
>         {"dfm", data("plate_features.stp"), "reach", "--way", "0", "0", "0"},
>         {"dfm", data("no_such_file.stp"), "walls", "--under", "1"}}) {
>     const Ran r = run(bad);
>     EXPECT_EQ(r.code, 1);
>     EXPECT_FALSE(r.err.empty());
>   }
> }
>
> // Mark 120: the STL that `fg mesh` writes reads back with the same triangles, each triangle has
> // its record beside it, and the parts have no open edge.
> TEST(Cli, MeshWritesAnStlWithTheRecordOfEveryTriangle) {
>   const fs::path dir = fresh_folder("mesh");
>   fs::create_directories(dir);
>   const auto engine = fg::api::Engine::create();
>   for (const std::string& file : {data("box.stp"), shape("block_with_hole.shape.json")}) {
>     const std::string to = (dir / "part.stl").string();
>     const Ran r = run({"mesh", file, "--out", to, "--json"});
>     ASSERT_EQ(r.code, 0) << r.err;
>     const fg::JsonValue v = parsed(r.out);
>     const std::uint64_t triangles = v.get("triangles")->count;
>     EXPECT_GT(triangles, 10U);
>     EXPECT_EQ(v.get("open_sides")->count, 0U);
>     EXPECT_GT(v.get("on_edges")->count, 0U);
>     EXPECT_EQ(v.get("not_refined")->count, 0U);
>
>     // The same mesh from the API.
>     const auto job = engine->load_file(file);
>     ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>     const auto program = job->scene()->program;
>     const auto evaluator = fg::eval::make_reference_evaluator(program, 1);
>     const fg::mesh::ExportMesh made =
>         fg::mesh::export_mesh(*program, *evaluator, {}, fg::null_job_context());
>     ASSERT_EQ(made.triangles.size() / 3, triangles);
>
>     // The file read back: the same triangles, corner by corner, as the single-precision
>     // numbers an STL holds.
>     fg::io::TriangleMesh back;
>     std::string why;
>     ASSERT_TRUE(fg::io::read_stl(read_file(to), back, why)) << why;
>     ASSERT_EQ(back.triangles.size(), made.triangles.size());
>     std::uint64_t differ = 0;
>     for (std::size_t i = 0; i < made.triangles.size(); ++i) {
>       const fg::Vec3& a = made.points[made.triangles[i]];
>       const fg::Vec3& b = back.points[back.triangles[i]];
>       const bool same = static_cast<float>(a.x) == static_cast<float>(b.x) &&
>                         static_cast<float>(a.y) == static_cast<float>(b.y) &&
>                         static_cast<float>(a.z) == static_cast<float>(b.z);
>       differ += same ? 0 : 1;
>     }
>     EXPECT_EQ(differ, 0U);
>     // One record a triangle: 16 hexadecimal digits, those of the API.
>     const std::string records = read_file(to + ".records");
>     EXPECT_EQ(records, fg::mesh::records_text(made));
>     EXPECT_EQ(count(records, "\n"), triangles);
>     EXPECT_EQ(records.size(), 17 * triangles);
>     EXPECT_EQ(records.find_first_not_of("0123456789abcdef\n"), std::string::npos);
>     std::cout << "[ measured ] fg mesh " << fs::path(file).filename().string() << ": " << triangles
>               << " triangles read back, " << differ << " corners differ, "
>               << v.get("on_edges")->count << " corners on an edge of the part, "
>               << v.get("on_corners")->count << " on a corner, " << v.get("open_sides")->count
>               << " open sides\n";
>   }
>   const Ran words = run({"mesh", data("box.stp"), "--out", (dir / "words.stl").string()});
>   EXPECT_EQ(words.code, 0) << words.err;
>   EXPECT_NE(words.out.find("0 open sides"), std::string::npos) << words.out;
>   EXPECT_EQ(run({"mesh", data("box.stp")}).code, 1);
>   EXPECT_EQ(run({"mesh", "--out", (dir / "none.stl").string()}).code, 1);
>   EXPECT_EQ(run({"mesh", data("box.stp"), "--out", (dir / "x.stl").string(), "--cell", "0"}).code,
>             1);
> }
>
> // Mark 125 on the command line: `fg features` lists the round features of an imported part,
> // and its list is the API's.
> TEST(Cli, FeaturesListsTheRoundFeaturesOfAnImportedPart) {
>   Ran r = run({"features", data("plate_features.stp")});
>   EXPECT_EQ(r.code, 0) << r.err;
>   EXPECT_NE(r.out.find("round features of the imported solids:"), std::string::npos) << r.out;
>   r = run({"features", data("plate_features.stp"), "--json"});
>   ASSERT_EQ(r.code, 0) << r.err;
>   const fg::JsonValue v = parsed(r.out);
>   const fg::JsonValue* round = v.get("round");
>   ASSERT_NE(round, nullptr);
>   const auto engine = fg::api::Engine::create();
>   const auto job = engine->load_file(data("plate_features.stp"));
>   ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>   const auto doc = fg::api::Document::open(job->scene());
>   const fg::JsonValue own = parsed(doc->round_features_json());
>   ASSERT_EQ(round->get("features")->items.size(), own.get("features")->items.size());
>   for (const char* number : {"recognized", "ambiguous", "unsupported"}) {
>     EXPECT_EQ(round->get(number)->count, own.get(number)->count) << number;
>   }
>   for (std::size_t i = 0; i < own.get("features")->items.size(); ++i) {
>     const fg::JsonValue& a = round->get("features")->items[i];
>     const fg::JsonValue& b = own.get("features")->items[i];
>     for (const char* text : {"kind", "state", "reason"}) {
>       EXPECT_EQ(a.get(text)->text, b.get(text)->text) << i << " " << text;
>     }
>     EXPECT_EQ(std::bit_cast<std::uint64_t>(a.get("radius")->number),
>               std::bit_cast<std::uint64_t>(b.get("radius")->number));
>     EXPECT_EQ(a.get("now")->get("state")->text, "ok");
>   }
>   // A design has no imported solid: no such list.
>   r = run({"features", shape("block_with_hole_feature.shape.json"), "--json"});
>   EXPECT_EQ(parsed(r.out).get("round"), nullptr);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Fingerprint_3]] - `imports` [EXTRACTED]
- [[Loaded_1]] - `contains` [EXTRACTED]
- [[Memory_4]] - `imports` [EXTRACTED]
- [[P1 criterion 9 fg inspect --json equals the stored report]] - `implements` [INFERRED]
- [[P1 tests by module]] - `implements` [INFERRED]
- [[Ran]] - `contains` [EXTRACTED]
- [[TEST()_6]] - `contains` [EXTRACTED]
- [[The commands of fg are a library (cli, probe, features, the model loader, view, its slices and the embedded page), so the tests can run them; both are clients of the facade]] - `references` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[bit]] - `imports` [EXTRACTED]
- [[checks.h]] - `imports` [EXTRACTED]
- [[cli.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[count()]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[data()_2]] - `contains` [EXTRACTED]
- [[document.h]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[export.h]] - `imports` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - `references` [EXTRACTED]
- [[filesystem]] - `imports` [EXTRACTED]
- [[fresh_folder()]] - `contains` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[json_number()]] - `contains` [EXTRACTED]
- [[json_value.h]] - `imports` [EXTRACTED]
- [[load()]] - `contains` [EXTRACTED]
- [[load_path()]] - `contains` [EXTRACTED]
- [[next_text()]] - `contains` [EXTRACTED]
- [[number_at()]] - `contains` [EXTRACTED]
- [[parsed()]] - `contains` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[read_file()_5]] - `contains` [EXTRACTED]
- [[reader.h]] - `imports` [EXTRACTED]
- [[report.h]] - `imports` [EXTRACTED]
- [[run()_5]] - `contains` [EXTRACTED]
- [[shape()_1]] - `contains` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[stl.h]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[unbase64()]] - `contains` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]
- [[view.h]] - `imports` [EXTRACTED]
- [[without_a_box()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344