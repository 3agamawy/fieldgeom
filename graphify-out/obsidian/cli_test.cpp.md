---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Reader and CLI Tests"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Reader_and_CLI_Tests
---

# cli_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/cli_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp) · 250 lines

Recent commits:

- 2026-12-04 · `f0e0731` · fg view: a file without a solid is called "no solid", not "failed"
- 2026-12-03 · `1f4a21e` · P1: inspection report, engine facade, fg inspect and fg view

Opening comment:

```cpp
// The `fg` tool: its commands, its exit codes, and the page that `fg view` writes.
```

> [!abstract]- Full source (250 lines)
> ```cpp
> // The `fg` tool: its commands, its exit codes, and the page that `fg view` writes.
> #include <gtest/gtest.h>
>
> #include <filesystem>
> #include <fstream>
> #include <sstream>
> #include <string>
> #include <vector>
>
> #include "cli.h"
> #include "fieldgeom/io/report.h"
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
>   r = run({"version"});
>   EXPECT_EQ(r.code, 0);
>   EXPECT_NE(r.out.find(FG_EXPECTED_VERSION_STRING), std::string::npos) << r.out;
>   EXPECT_NE(r.out.find("engine interface 0.1.0"), std::string::npos) << r.out;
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
>   EXPECT_EQ(r.out.rfind("{\n  \"report_version\": 1,", 0), 0u) << r.out.substr(0, 80);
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
>   EXPECT_NE(r.out.find("(12 edges, 0 not drawn, 0 errors, 0 warnings)"), std::string::npos);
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
>   EXPECT_NE(r.out.find("(0 edges, 0 not drawn, 0 errors, 0 warnings)"), std::string::npos) << r.out;
>
>   const std::string index = read_file(dir / "index.html");
>   EXPECT_NE(index.find("<td class=\"nosolid\">no solid</td>"), std::string::npos) << index;
>   EXPECT_NE(index.find("no solid was read"), std::string::npos) << index;
>   // It keeps the colour of "failed".
>   EXPECT_NE(index.find(".failed,.nosolid{color:#ff6b6b}"), std::string::npos) << index;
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
>   for (const char* mark : {"FG_TITLE", "FG_REPORT", "FG_MODEL"}) {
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
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[P1 criterion 9 fg inspect --json equals the stored report]] - `implements` [INFERRED]
- [[P1 tests by module]] - `implements` [INFERRED]
- [[Ran]] - `contains` [EXTRACTED]
- [[TEST()_10]] - `contains` [EXTRACTED]
- [[The commands of fg are a library (cli, view and the embedded page), so the tests can run them; both are clients of the facade]] - `references` [EXTRACTED]
- [[cli.h]] - `imports` [EXTRACTED]
- [[count()]] - `contains` [EXTRACTED]
- [[data()]] - `contains` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report and CLI tests]] - `references` [EXTRACTED]
- [[filesystem]] - `imports` [EXTRACTED]
- [[fresh_folder()]] - `contains` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[read_file()_1]] - `contains` [EXTRACTED]
- [[reader.h]] - `imports` [EXTRACTED]
- [[report.h]] - `imports` [EXTRACTED]
- [[run()_1]] - `contains` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[string_39]] - `imports` [EXTRACTED]
- [[vector_42]] - `imports` [EXTRACTED]
- [[view.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Reader_and_CLI_Tests