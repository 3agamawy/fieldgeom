---
source_file: "tests/report_test.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# report_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/report_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp) · 295 lines

Recent commits:

- 2026-12-03 · `1f4a21ed` · P1: inspection report, engine facade, fg inspect and fg view

Opening comment:

```cpp
// The inspection report: its JSON writer, the stored expected report of every generated test
// file (P1 criterion 9), and the bounding box of whole assemblies.
```

> [!abstract]- Full source (295 lines)
> ```cpp
> // The inspection report: its JSON writer, the stored expected report of every generated test
> // file (P1 criterion 9), and the bounding box of whole assemblies.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cctype>
> #include <cmath>
> #include <cstdlib>
> #include <filesystem>
> #include <fstream>
> #include <functional>
> #include <limits>
> #include <sstream>
> #include <string>
> #include <vector>
>
> #include "cli.h"
> #include "fieldgeom/brep/tessellate.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/io/report.h"
> #include "fieldgeom/step/reader.h"
>
> namespace {
>
> namespace fs = std::filesystem;
>
> const fs::path kModels = fs::path(FG_TEST_DATA_DIR) / "step";
> const fs::path kReports = kModels / "reports";
>
> bool read_file(const fs::path& path, std::string& out) {
>   std::ifstream in(path, std::ios::binary);
>   if (!in) return false;
>   std::ostringstream all;
>   all << in.rdbuf();
>   out = all.str();
>   return true;
> }
>
> std::vector<std::string> model_names() {
>   std::vector<std::string> names;
>   for (const fs::directory_entry& e : fs::directory_iterator(kModels)) {
>     if (e.path().extension() == ".stp") names.push_back(e.path().filename().string());
>   }
>   std::sort(names.begin(), names.end());
>   return names;
> }
>
> bool update_wanted() {
> #ifdef _MSC_VER
> #pragma warning(push)
> #pragma warning(disable : 4996)  // getenv: read before any thread exists
> #endif
>   const char* const value = std::getenv("FG_UPDATE_REPORTS");
> #ifdef _MSC_VER
> #pragma warning(pop)
> #endif
>   return value != nullptr && std::string(value) == "1";
> }
>
> fg::io::ImportResult read_model(const std::string& name) {
>   std::string bytes;
>   EXPECT_TRUE(read_file(kModels / name, bytes)) << name;
>   return fg::step::read(bytes, name, fg::null_job_context());
> }
>
> // ------------------------------------------------------------------------------------ the writer
> TEST(Json, StringsAreEscaped) {
>   EXPECT_EQ(fg::json_string("plain"), "\"plain\"");
>   EXPECT_EQ(fg::json_string("a\"b\\c"), "\"a\\\"b\\\\c\"");
>   EXPECT_EQ(fg::json_string("line\nnext\ttab"), "\"line\\nnext\\ttab\"");
>   EXPECT_EQ(fg::json_string(std::string_view("\x01\x1f\x7f", 3)), "\"\\u0001\\u001f\\u007f\"");
>   EXPECT_EQ(fg::json_string(std::string_view("a\0b", 3)), "\"a\\u0000b\"");
> }
>
> TEST(Json, NothingInAStringCanEndAScriptBlock) {
>   // The report is written into a web page: a name from a file must not be able to close the
>   // block it stands in or to open a comment.
>   const std::string s = fg::json_string("</script><!-- <b>");
>   EXPECT_EQ(s.find('<'), std::string::npos) << s;
>   EXPECT_EQ(s, "\"\\u003c/script>\\u003c!-- \\u003cb>\"");
> }
>
> TEST(Json, TextThatIsNotUtf8IsReplaced) {
>   EXPECT_EQ(fg::json_string("\xC3\xA9"), "\"\xC3\xA9\"");                   // e acute: kept
>   EXPECT_EQ(fg::json_string("\xE2\x82\xAC"), "\"\xE2\x82\xAC\"");           // euro sign: kept
>   EXPECT_EQ(fg::json_string("\xF0\x9F\x98\x80"), "\"\xF0\x9F\x98\x80\"");   // four bytes: kept
>   EXPECT_EQ(fg::json_string("a\xFFz"), "\"a\\ufffdz\"");                    // never valid
>   EXPECT_EQ(fg::json_string("a\xC3"), "\"a\\ufffd\"");                      // cut short
>   EXPECT_EQ(fg::json_string("\xC0\xAF"), "\"\\ufffd\\ufffd\"");             // overlong
>   EXPECT_EQ(fg::json_string("\xED\xA0\x80"), "\"\\ufffd\\ufffd\\ufffd\"");  // a surrogate
>   EXPECT_EQ(fg::json_string("\x80"), "\"\\ufffd\"");                        // a stray tail
> }
>
> TEST(Json, NumbersAreShortAndReadBackExactly) {
>   const auto text = [](double v) {
>     fg::JsonWriter j;
>     j.number(v);
>     std::string s = j.take();
>     s.pop_back();  // the final line end
>     return s;
>   };
>   EXPECT_EQ(text(0.0), "0");
>   EXPECT_EQ(text(-0.0), "0");
>   EXPECT_EQ(text(40.0), "40");
>   EXPECT_EQ(text(-12.5), "-12.5");
>   EXPECT_EQ(text(0.1), "0.1");
>   EXPECT_EQ(text(std::numeric_limits<double>::infinity()), "null");
>   EXPECT_EQ(text(std::nan("")), "null");
>   for (const double v : {1.0 / 3.0, 25.4, 30.5 + 20.0 * (std::sqrt(2.0) - 1.0), 1e-9, 6.02e23,
>                          -2.2250738585072014e-308, 123456789.125}) {
>     const std::string s = text(v);
>     EXPECT_EQ(std::strtod(s.c_str(), nullptr), v) << s;
>     EXPECT_EQ(s.find_first_not_of("0123456789+-.e"), std::string::npos) << s;
>   }
>   fg::JsonWriter j;
>   j.begin_array(true).single(0.1).single(1.0 / 3.0).single(-0.0).integer(-7).count(7).end_array();
>   EXPECT_EQ(j.take(), "[0.1, 0.33333334, 0, -7, 7]\n");
> }
>
> TEST(Json, TheLayoutIsFixed) {
>   fg::JsonWriter j;
>   j.begin_object();
>   j.key("name").text("x");
>   j.key("empty").begin_array().end_array();
>   j.key("point").begin_object(true).key("x").number(1).key("on").flag(true).end_object();
>   j.key("list").begin_array();
>   j.begin_array(true).number(1).number(2).end_array();
>   j.null();
>   j.end_array();
>   j.end_object();
>   EXPECT_EQ(j.take(),
>             "{\n"
>             "  \"name\": \"x\",\n"
>             "  \"empty\": [],\n"
>             "  \"point\": {\"x\": 1, \"on\": true},\n"
>             "  \"list\": [\n"
>             "    [1, 2],\n"
>             "    null\n"
>             "  ]\n"
>             "}\n");
> }
>
> // ---------------------------------------------------------------------------- the stored reports
> class StoredReport : public testing::TestWithParam<std::string> {};
>
> // `fg inspect --json` gives, byte for byte, the report that is stored for the file. To store
> // the reports again after a deliberate change, run the tests once with FG_UPDATE_REPORTS=1 and
> // read the differences before committing them.
> TEST_P(StoredReport, IsWhatInspectPrints) {
>   const std::string name = GetParam();
>   const std::string path = (kModels / name).string();
>   std::string out, err;
>   const int code = fg::cli::run({"inspect", path, "--json"}, out, err);
>   EXPECT_TRUE(code == 0 || code == 2) << err;
>   EXPECT_TRUE(err.empty()) << err;
>
>   std::string again, err2;
>   EXPECT_EQ(fg::cli::run({"inspect", path, "--json"}, again, err2), code);
>   EXPECT_EQ(again, out) << "two runs gave different reports";
>
>   // Read another way, the report is the same: without the tool and the engine.
>   const fg::io::ImportResult direct = read_model(name);
>   EXPECT_EQ(fg::io::report_json(direct, fg::io::measure(direct)), out);
>   EXPECT_EQ(code == 2, direct.diagnostics.has_errors());
>
>   const fs::path stored_at = kReports / (name + ".json");
>   if (update_wanted()) {
>     fs::create_directories(kReports);
>     std::ofstream(stored_at, std::ios::binary) << out;
>     return;
>   }
>   std::string stored;
>   ASSERT_TRUE(read_file(stored_at, stored)) << "no stored report: " << stored_at.string();
>   if (out != stored) {
>     std::size_t at = 0;
>     while (at < out.size() && at < stored.size() && out[at] == stored[at]) ++at;
>     const std::size_t from = out.rfind('\n', at) == std::string::npos ? 0 : out.rfind('\n', at) + 1;
>     ADD_FAILURE() << name << ": the report differs from the stored one at byte " << at
>                   << ".\n  now:    " << out.substr(from, 160)
>                   << "\n  stored: " << stored.substr(std::min(from, stored.size()), 160);
>   }
> }
>
> INSTANTIATE_TEST_SUITE_P(Report, StoredReport, testing::ValuesIn(model_names()),
>                          [](const testing::TestParamInfo<std::string>& info) {
>                            std::string name = info.param.substr(0, info.param.size() - 4);
>                            for (char& c : name) {
>                              if (!std::isalnum(static_cast<unsigned char>(c))) c = '_';
>                            }
>                            return name;
>                          });
>
> TEST(Report, EveryModelHasAStoredReportAndNoReportIsLeftOver) {
>   const std::vector<std::string> models = model_names();
>   ASSERT_GE(models.size(), 38u);
>   std::vector<std::string> reports;
>   for (const fs::directory_entry& e : fs::directory_iterator(kReports)) {
>     reports.push_back(e.path().filename().string());
>   }
>   std::sort(reports.begin(), reports.end());
>   std::vector<std::string> wanted;
>   for (const std::string& m : models) wanted.push_back(m + ".json");
>   EXPECT_EQ(reports, wanted);
> }
>
> TEST(Report, NamesTheFileWithoutItsFolders) {
>   const fg::io::ImportResult r = read_model("box.stp");
>   const std::string json = fg::io::report_json(r, fg::io::measure(r));
>   EXPECT_NE(json.find("\"name\": \"box.stp\""), std::string::npos);
>   EXPECT_EQ(json.find(kModels.string()), std::string::npos);
>   EXPECT_EQ(json.find(kModels.generic_string()), std::string::npos);
>   EXPECT_EQ(json.back(), '\n');
>   EXPECT_EQ(json.find('\r'), std::string::npos);
> }
>
> TEST(Report, TheTextFormSaysTheSame) {
>   const fg::io::ImportResult r = read_model("assembly_nauo.stp");
>   const std::string text = fg::io::report_text(r, fg::io::measure(r));
>   for (const char* expected :
>        {"assembly_nauo.stp: STEP", "Model: 3 parts, 3 solids (3 closed)", "inch (1 = 25.4 mm)",
>         "bounding box (mm): min (0, 0, -20)  max (80, 60, 28)  size 80 x 60 x 48",
>         "Assembly: ", "9 placed parts", "Diagnostics: 0 errors, 0 warnings"}) {
>     EXPECT_NE(text.find(expected), std::string::npos) << expected << "\n" << text;
>   }
>   const fg::io::ImportResult damaged = read_model("box_truncated.stp");
>   const std::string none = fg::io::report_text(damaged, fg::io::measure(damaged));
>   EXPECT_NE(none.find("THE FILE IS NOT COMPLETE"), std::string::npos) << none;
>   EXPECT_NE(none.find("bounding box (mm): none"), std::string::npos) << none;
> }
>
> // ------------------------------------------------------------------------- the box of assemblies
> // The total box against a walk of the tree written here: every edge of every placed part as a
> // fine polyline, moved to where the part stands.
> struct Box {
>   fg::Vec3 min{1e300, 1e300, 1e300};
>   fg::Vec3 max{-1e300, -1e300, -1e300};
>   std::uint64_t placed = 0;
> };
>
> void walk(const fg::io::ImportResult& r, std::uint32_t component, const fg::Transform& to_root,
>           Box& box) {
>   const fg::io::Component& c = r.assembly.components[component];
>   if (c.part >= 0) {
>     ++box.placed;
>     const fg::brep::Model& m = r.parts[static_cast<std::size_t>(c.part)].model;
>     std::vector<fg::Vec3> points;
>     for (const fg::brep::Edge& e : m.edges) {
>       ASSERT_TRUE(fg::brep::edge_polyline(m, e, 1e-5, points));
>     }
>     for (const fg::brep::Vertex& v : m.vertices) points.push_back(v.point);
>     for (const fg::Vec3& local : points) {
>       const fg::Vec3 p = fg::to_world(to_root, local);
>       box.min = {std::min(box.min.x, p.x), std::min(box.min.y, p.y), std::min(box.min.z, p.z)};
>       box.max = {std::max(box.max.x, p.x), std::max(box.max.y, p.y), std::max(box.max.z, p.z)};
>     }
>   }
>   for (const fg::io::Occurrence& o : c.children) {
>     walk(r, o.component, fg::compose(to_root, o.to_parent), box);
>   }
> }
>
> TEST(Report, TheTotalBoxHoldsEveryPlacedPart) {
>   for (const char* name : {"assembly_nauo.stp", "assembly_mapped.stp", "assembly_swapped.stp",
>                            "assembly_cycle.stp", "bracket_inch.stp"}) {
>     SCOPED_TRACE(name);
>     const fg::io::ImportResult r = read_model(name);
>     const fg::io::ModelExtent x = fg::io::measure(r);
>     Box box;
>     for (const std::uint32_t root : r.assembly.roots) walk(r, root, fg::Transform{}, box);
>     ASSERT_GT(box.placed, 0u);
>     EXPECT_EQ(x.placed_parts, box.placed);
>     EXPECT_TRUE(x.tight);
>     EXPECT_TRUE(x.complete);
>     ASSERT_TRUE(x.total.valid);
>     // The walk's polylines lie inside the curves by at most their chord tolerance, so the
>     // exact box is the larger one, by no more than that.
>     const double pairs[6][2] = {{box.min.x, x.total.min.x}, {box.min.y, x.total.min.y},
>                                 {box.min.z, x.total.min.z}, {x.total.max.x, box.max.x},
>                                 {x.total.max.y, box.max.y}, {x.total.max.z, box.max.z}};
>     for (const auto& pair : pairs) {
>       EXPECT_GE(pair[0] - pair[1], -1e-9);
>       EXPECT_LE(pair[0] - pair[1], 2e-5);
>     }
>   }
> }
>
> TEST(Report, AModelWithoutSolidsHasNoBox) {
>   const fg::io::ImportResult r = read_model("box_truncated.stp");
>   const fg::io::ModelExtent x = fg::io::measure(r);
>   EXPECT_FALSE(x.total.valid);
>   EXPECT_EQ(x.placed_parts, 0u);
>   EXPECT_NE(fg::io::report_json(r, x).find("\"box_mm\": null"), std::string::npos);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Box_1]] - `contains` [EXTRACTED]
- [[P1 criterion 10 determinism across runs, thread counts and compilers]] - `implements` [INFERRED]
- [[P1 criterion 9 fg inspect --json equals the stored report]] - `implements` [INFERRED]
- [[P1 tests by module]] - `implements` [INFERRED]
- [[StoredReport]] - `contains` [EXTRACTED]
- [[TEST()_24]] - `contains` [EXTRACTED]
- [[TEST_P()_1]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cctype]] - `imports` [EXTRACTED]
- [[cli.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - `references` [EXTRACTED]
- [[filesystem]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[limits]] - `imports` [EXTRACTED]
- [[model_names()]] - `contains` [EXTRACTED]
- [[read_file()_5]] - `contains` [EXTRACTED]
- [[read_model()]] - `contains` [EXTRACTED]
- [[reader.h]] - `imports` [EXTRACTED]
- [[report.h]] - `imports` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[string_67]] - `imports` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[update_wanted()_1]] - `contains` [EXTRACTED]
- [[vector_70]] - `imports` [EXTRACTED]
- [[walk()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission