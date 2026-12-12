---
source_file: "tests/shape_v1_test.cpp"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# shape_v1_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/shape_v1_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_v1_test.cpp) · 210 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// docs/specs/STEPS_1_TO_7.md, step #5 (marks 79 to 81): the shape file, version 1, as it was
// frozen. What that is: docs/specs/SHAPE_FORMAT.md. The schema is checked from Python
// (tools/check_shape_schema.py) on the same case files that are read here.
//
// tests/data/shape_cases holds three folders. good: the reader takes each. refused and
// refused_by_reader: the reader refuses each, with the code that the name of the file starts
// with ("shape.version__2.shape.json").
```

> [!abstract]- Full source (210 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // docs/specs/STEPS_1_TO_7.md, step #5 (marks 79 to 81): the shape file, version 1, as it was
> // frozen. What that is: docs/specs/SHAPE_FORMAT.md. The schema is checked from Python
> // (tools/check_shape_schema.py) on the same case files that are read here.
> //
> // tests/data/shape_cases holds three folders. good: the reader takes each. refused and
> // refused_by_reader: the reader refuses each, with the code that the name of the file starts
> // with ("shape.version__2.shape.json").
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cstdlib>
> #include <filesystem>
> #include <fstream>
> #include <iostream>
> #include <iterator>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/graph/shape.h"
>
> namespace {
>
> namespace fs = std::filesystem;
> using fg::graph::Shape;
>
> std::string read(const fs::path& file) {
>   std::ifstream in(file, std::ios::binary);
>   return std::string(std::istreambuf_iterator<char>(in), {});
> }
> fs::path data(const std::string& folder) { return fs::path(FG_TEST_DATA_DIR) / folder; }
> std::vector<fs::path> shapes_in(const fs::path& folder) {
>   std::vector<fs::path> out;
>   std::error_code none;
>   for (const fs::directory_entry& e : fs::directory_iterator(folder, none)) {
>     const std::string name = e.path().filename().string();
>     const std::string end = ".shape.json";
>     if (name.size() > end.size() && name.compare(name.size() - end.size(), end.size(), end) == 0) {
>       out.push_back(e.path());
>     }
>   }
>   std::sort(out.begin(), out.end());
>   return out;
> }
> // The message of the first error with this code. Empty: there is none.
> std::string said(const fg::Diagnostics& found, const std::string& code) {
>   for (const fg::Diagnostic& d : found.items()) {
>     if (d.severity == fg::Severity::Error && d.code == code) return d.message;
>   }
>   return {};
> }
> std::string all(const fg::Diagnostics& found) {
>   std::string out;
>   for (const fg::Diagnostic& d : found.items()) out += d.code + ": " + d.message + "\n";
>   return out;
> }
> bool set_to_rewrite() {
> #ifdef _MSC_VER
> #pragma warning(push)
> #pragma warning(disable : 4996)  // getenv: read here only, never written
> #endif
>   const char* v = std::getenv("FG_REWRITE_SHAPES");
> #ifdef _MSC_VER
> #pragma warning(pop)
> #endif
>   return v != nullptr && std::string(v) == "1";
> }
>
> const char* const kBall =
>     "\"root\": 1, \"nodes\": [{\"id\": 1, \"kind\": \"sphere\", \"args\": [10]}]}";
>
> }  // namespace
>
> // Mark 79.
> TEST(ShapeV1, TheVersionIsTheFirstMemberAndItIsOne) {
>   Shape ball;
>   ball.root = ball.graph.add(fg::graph::Kind::Sphere, {}, {10.0});
>   const std::string text = fg::graph::to_json(ball);
>   EXPECT_EQ(text.rfind("{\n  \"schema_version\": 1,\n", 0), 0U) << text;
>   EXPECT_EQ(text.find("fieldgeom_shape"), std::string::npos) << text;
>   EXPECT_EQ(fg::graph::kShapeVersion, 1U);
> }
>
> TEST(ShapeV1, TheEarlierSpellingReadsAsTheSameShape) {
>   Shape now;
>   Shape earlier;
>   fg::Diagnostics found;
>   ASSERT_TRUE(fg::graph::from_json(std::string("{\"schema_version\": 1, ") + kBall, now, found))
>       << all(found);
>   ASSERT_TRUE(
>       fg::graph::from_json(std::string("{\"fieldgeom_shape\": 1, ") + kBall, earlier, found))
>       << all(found);
>   EXPECT_EQ(now, earlier);
>   EXPECT_EQ(fg::graph::to_json(now), fg::graph::to_json(earlier));
>   EXPECT_FALSE(found.has_errors());
> }
>
> TEST(ShapeV1, AnotherVersionIsRefusedAndTheMessageNamesTheOneThatIsRead) {
>   for (const char* member : {"schema_version", "fieldgeom_shape"}) {
>     Shape out;
>     fg::Diagnostics found;
>     EXPECT_FALSE(fg::graph::from_json(std::string("{\"") + member + "\": 2, " + kBall, out, found));
>     const std::string message = said(found, "shape.version");
>     EXPECT_NE(message.find("version 2"), std::string::npos) << all(found);
>     EXPECT_NE(message.find("version 1"), std::string::npos) << all(found);
>   }
>   // Both spellings in one file: which of them counts is not for the reader to guess.
>   Shape out;
>   fg::Diagnostics found;
>   EXPECT_FALSE(fg::graph::from_json(
>       std::string("{\"schema_version\": 1, \"fieldgeom_shape\": 1, ") + kBall, out, found));
>   EXPECT_NE(said(found, "shape.version"), "") << all(found);
> }
>
> // Mark 80.
> TEST(ShapeV1, EveryGoodCaseIsRead) {
>   const std::vector<fs::path> files = shapes_in(data("shape_cases") / "good");
>   EXPECT_GE(files.size(), 8U);
>   for (const fs::path& file : files) {
>     Shape out;
>     fg::Diagnostics found;
>     EXPECT_TRUE(fg::graph::from_json(read(file), out, found)) << file.filename().string() << "\n"
>                                                               << all(found);
>     // Written, read and written again: the same bytes.
>     const std::string once = fg::graph::to_json(out);
>     Shape again;
>     fg::Diagnostics none;
>     ASSERT_TRUE(fg::graph::from_json(once, again, none)) << file.filename().string();
>     EXPECT_EQ(fg::graph::to_json(again), once) << file.filename().string();
>     EXPECT_EQ(again, out) << file.filename().string();
>   }
> }
>
> TEST(ShapeV1, EveryBadCaseIsRefusedWithItsCodeAndNothingIsHalfRead) {
>   std::size_t cases = 0;
>   for (const char* folder : {"refused", "refused_by_reader"}) {
>     const std::vector<fs::path> files = shapes_in(data("shape_cases") / folder);
>     EXPECT_GE(files.size(), 9U) << folder;
>     for (const fs::path& file : files) {
>       const std::string name = file.filename().string();
>       const std::string code = name.substr(0, name.find("__"));
>       Shape out;
>       out.root = fg::graph::NodeId{77};
>       const Shape before = out;
>       fg::Diagnostics found;
>       EXPECT_FALSE(fg::graph::from_json(read(file), out, found)) << name;
>       EXPECT_NE(said(found, code), "") << name << " is not refused as " << code << ":\n"
>                                        << all(found);
>       EXPECT_EQ(out, before) << name;
>       ++cases;
>     }
>   }
>   std::cout << "[ measured ] " << cases << " bad files, each refused with its code\n";
> }
>
> TEST(ShapeV1, AReservedNameIsRefusedByName) {
>   for (const char* name : {"profiles", "revolves", "profile2d", "revolve", "sweep"}) {
>     const fs::path file =
>         data("shape_cases") / "refused" / (std::string("shape.reserved__") + name + ".shape.json");
>     Shape out;
>     fg::Diagnostics found;
>     EXPECT_FALSE(fg::graph::from_json(read(file), out, found)) << name;
>     const std::string message = said(found, "shape.reserved");
>     EXPECT_NE(message.find(std::string("\"") + name + "\""), std::string::npos) << all(found);
>     EXPECT_NE(message.find("reserved"), std::string::npos) << all(found);
>   }
> }
>
> // Mark 81. FG_REWRITE_SHAPES=1 writes each file as the engine writes it, where a file is to be
> // brought into the one form on purpose.
> TEST(ShapeV1, ReadingAFileAndWritingItGivesTheSameBytes) {
>   std::size_t files = 0;
>   for (const char* folder : {"shape", "oracle"}) {
>     const std::vector<fs::path> list = shapes_in(data(folder));
>     EXPECT_GE(list.size(), 7U) << folder;
>     for (const fs::path& file : list) {
>       const std::string text = read(file);
>       Shape shape;
>       fg::Diagnostics found;
>       ASSERT_TRUE(fg::graph::from_json(text, shape, found)) << file.filename().string() << "\n"
>                                                             << all(found);
>       const std::string written = fg::graph::to_json(shape);
>       if (written != text && set_to_rewrite()) {
>         std::ofstream(file, std::ios::binary) << written;
>         std::cout << "rewritten: " << file.filename().string() << "\n";
>         continue;
>       }
>       EXPECT_EQ(written, text) << file.filename().string();
>       EXPECT_EQ(fg::graph::to_json(shape), written);
>       ++files;
>     }
>   }
>   // The parts of the speed test keep the earlier spelling: the programs beside them were built
>   // before the freeze. Written, they are in the one form, and stay in it.
>   const std::vector<fs::path> parts =
>       shapes_in(fs::path(FG_TEST_DATA_DIR) / ".." / ".." / "speedtest" / "parts");
>   EXPECT_GE(parts.size(), 10U);
>   for (const fs::path& file : parts) {
>     Shape shape;
>     fg::Diagnostics found;
>     ASSERT_TRUE(fg::graph::from_json(read(file), shape, found)) << file.filename().string();
>     const std::string written = fg::graph::to_json(shape);
>     Shape again;
>     ASSERT_TRUE(fg::graph::from_json(written, again, found)) << file.filename().string();
>     EXPECT_EQ(fg::graph::to_json(again), written) << file.filename().string();
>   }
>   std::cout << "[ measured ] " << files << " files read and written: the same bytes. "
>             << parts.size() << " files of the speed test: written twice, the same bytes\n";
> }
> ```
<!-- context:end -->

## Connections
- [[TEST()_14]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[all()]] - `contains` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[data()_1]] - `contains` [EXTRACTED]
- [[filesystem]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[iterator]] - `imports` [EXTRACTED]
- [[read()_3]] - `contains` [EXTRACTED]
- [[said()]] - `contains` [EXTRACTED]
- [[set_to_rewrite()]] - `contains` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[shapes_in()]] - `contains` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344