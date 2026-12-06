---
source_file: "tests/real_files_test.cpp"
type: "code"
community: "Core Headers and Tests"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Core_Headers_and_Tests
---

# real_files_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/real_files_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp) · 171 lines

Recent commits:

- 2026-12-03 · `1f4a21e` · P1: inspection report, engine facade, fg inspect and fg view
- 2026-12-03 · `1041823` · P1: exchange-file test on the real sample files

Opening comment:

```cpp
// Real STEP files. Everything under samples/ is read, whatever it is. The folder is never
// committed (docs/DECISIONS.md, P9), so these tests skip themselves when it holds no STEP file.
```

> [!abstract]- Full source (171 lines)
> ```cpp
> // Real STEP files. Everything under samples/ is read, whatever it is. The folder is never
> // committed (docs/DECISIONS.md, P9), so these tests skip themselves when it holds no STEP file.
> #include <algorithm>
> #include <chrono>
> #include <cmath>
> #include <cstdio>
> #include <filesystem>
> #include <string>
> #include <system_error>
> #include <vector>
>
> #include <gtest/gtest.h>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/brep/tessellate.h"
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/io/report.h"
> #include "fieldgeom/io/source.h"
> #include "fieldgeom/step/part21.h"
>
> namespace {
>
> namespace fs = std::filesystem;
>
> std::vector<fs::path> sample_files() {
>   std::vector<fs::path> files;
>   std::error_code ec;
>   const fs::path root = FG_SAMPLES_DIR;
>   if (!fs::is_directory(root, ec)) return files;
>   for (fs::recursive_directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
>     if (!it->is_regular_file(ec)) continue;
>     std::string ext = it->path().extension().string();
>     for (char& c : ext) c = (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
>     if (ext == ".stp" || ext == ".step" || ext == ".p21") files.push_back(it->path());
>   }
>   std::sort(files.begin(), files.end());
>   return files;
> }
>
> TEST(RealFiles, ExchangeFileLayer) {
>   const auto files = sample_files();
>   if (files.empty()) GTEST_SKIP() << "no STEP files under samples/";
>   for (const fs::path& path : files) {
>     SCOPED_TRACE(path.string());
>     fg::io::FileSource source(path.string());
>     ASSERT_TRUE(source.ok());
>     std::string bytes;
>     ASSERT_TRUE(fg::io::read_all(source, 1ull << 31, bytes));
>     fg::Diagnostics diags;
>     const auto t0 = std::chrono::steady_clock::now();
>     const auto file = fg::step::parse_exchange_file(bytes, diags, fg::null_job_context());
>     const double seconds =
>         std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
>     std::string codes;
>     for (const auto& c : diags.by_code()) {
>       codes += " " + c.code + "=" + std::to_string(c.total);
>     }
>     std::printf("[ measured ] %-44s %8.2f MB %8zu instances %6.3f s%s\n",
>                 std::string(fg::io::base_name(source.name())).c_str(),
>                 static_cast<double>(bytes.size()) / 1e6, file.instances.size(), seconds,
>                 codes.c_str());
>     EXPECT_TRUE(file.is_step);
>     EXPECT_TRUE(file.complete);
>     // These files come from released CAD systems: the text layer must take all of them whole.
>     EXPECT_EQ(diags.count("step.syntax"), 0u);
>     EXPECT_EQ(diags.count("step.truncated"), 0u);
>     EXPECT_EQ(diags.count("step.duplicate_id"), 0u);
>     for (const auto& d : diags.items()) {
>       if (d.severity != fg::Severity::Info) {
>         std::printf("             %s line %u: %s\n", d.code.c_str(), d.line, d.message.c_str());
>       }
>     }
>   }
> }
>
> // P1 criterion 12: every file is read to the end through the engine, as a client reads it,
> // without a crash or a hang, and every instance in it is accounted for (criterion 7). What the
> // reader made of each file is printed: the P1 report quotes these lines.
> TEST(RealFiles, WholeImport) {
>   const auto files = sample_files();
>   if (files.empty()) GTEST_SKIP() << "no STEP files under samples/";
>   const auto engine = fg::api::Engine::create();
>   std::uint64_t solids = 0, closed = 0, edges = 0, not_drawn = 0, errors = 0;
>   double slowest = 0.0;
>   for (const fs::path& path : files) {
>     SCOPED_TRACE(path.string());
>     const auto t0 = std::chrono::steady_clock::now();
>     const auto job = engine->import_file(path.string());
>     ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded) << job->failure();
>     const fg::io::ImportResult& r = job->result();
>     const fg::io::ModelExtent extent = fg::io::measure(r);
>     const double seconds =
>         std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
>     slowest = std::max(slowest, seconds);
>     EXPECT_LT(seconds, 60.0) << "reading took far longer than a file of this size should";
>
>     // Nothing is skipped silently: every instance is read, ignored by a rule, or reported.
>     const fg::io::Accounting& a = r.accounting;
>     EXPECT_GT(a.instances, 0u);
>     EXPECT_EQ(a.instances, a.used + a.ignored + a.reported);
>     fg::io::Accounting sum;
>     for (const fg::io::CensusEntry& c : r.census) {
>       EXPECT_EQ(c.count, c.used + c.ignored + c.reported) << c.type;
>       sum.instances += c.count;
>       sum.used += c.used;
>       sum.ignored += c.ignored;
>       sum.reported += c.reported;
>     }
>     EXPECT_EQ(sum.instances, a.instances);
>     EXPECT_EQ(sum.used, a.used);
>     EXPECT_EQ(sum.ignored, a.ignored);
>     EXPECT_EQ(sum.reported, a.reported);
>
>     // Every solid can be measured, and every edge is drawn or counted as not drawn.
>     std::uint64_t file_solids = 0, file_closed = 0, file_edges = 0, file_not_drawn = 0;
>     std::vector<fg::Vec3> points;
>     for (std::size_t p = 0; p < r.parts.size(); ++p) {
>       const fg::brep::Model& m = r.parts[p].model;
>       ASSERT_EQ(extent.solids[p].size(), m.solids.size());
>       for (std::size_t s = 0; s < m.solids.size(); ++s) {
>         ++file_solids;
>         const fg::brep::Extent& box = extent.solids[p][s];
>         if (box.valid) {
>           for (const double v :
>                {box.min.x, box.min.y, box.min.z, box.max.x, box.max.y, box.max.z}) {
>             EXPECT_TRUE(std::isfinite(v));
>           }
>         }
>         const bool is_closed = s < r.parts[p].check.solids.size() &&
>                                std::all_of(r.parts[p].check.solids[s].shells.begin(),
>                                            r.parts[p].check.solids[s].shells.end(),
>                                            [](const fg::brep::ShellCheck& c) { return c.closed; });
>         file_closed += is_closed ? 1 : 0;
>       }
>       for (const fg::brep::Edge& e : m.edges) {
>         points.clear();
>         ++file_edges;
>         if (!fg::brep::edge_polyline(m, e, 0.01, points)) {
>           ++file_not_drawn;
>           EXPECT_TRUE(points.empty());
>         } else {
>           EXPECT_GE(points.size(), 2u);
>         }
>       }
>     }
>     std::printf(
>         "[ measured ] %-44s %2zu parts %3llu solids (%llu closed) %5llu edges "
>         "(%llu not drawn) %llu errors %4llu warnings %6.3f s\n",
>         std::string(fg::io::base_name(path.string())).c_str(), r.parts.size(),
>         static_cast<unsigned long long>(file_solids), static_cast<unsigned long long>(file_closed),
>         static_cast<unsigned long long>(file_edges),
>         static_cast<unsigned long long>(file_not_drawn),
>         static_cast<unsigned long long>(r.diagnostics.total(fg::Severity::Error)),
>         static_cast<unsigned long long>(r.diagnostics.total(fg::Severity::Warning)), seconds);
>     solids += file_solids;
>     closed += file_closed;
>     edges += file_edges;
>     not_drawn += file_not_drawn;
>     errors += r.diagnostics.total(fg::Severity::Error);
>   }
>   std::printf(
>       "[ measured ] %zu files: %llu solids, %llu closed, %llu edges, %llu not drawn, "
>       "%llu errors, slowest file %.3f s (read and measured)\n",
>       files.size(), static_cast<unsigned long long>(solids),
>       static_cast<unsigned long long>(closed), static_cast<unsigned long long>(edges),
>       static_cast<unsigned long long>(not_drawn), static_cast<unsigned long long>(errors), slowest);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[P1 criterion 12 every real file under samples loads]] - `implements` [INFERRED]
- [[P1.12 real files (37 public files and two of the user's)]] - `implements` [INFERRED]
- [[Process P9 the public sample files are 33 NIST PMI test cases and files from the implementor forum's test rounds]] - `references` [INFERRED]
- [[TEST()_1]] - `contains` [EXTRACTED]
- [[The tests are told where samples and the test data live]] - `references` [INFERRED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[check.h]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report and CLI tests]] - `references` [EXTRACTED]
- [[filesystem]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[part21.h]] - `imports` [EXTRACTED]
- [[report.h]] - `imports` [EXTRACTED]
- [[sample_files()]] - `contains` [EXTRACTED]
- [[source.h]] - `imports` [EXTRACTED]
- [[string_42]] - `imports` [EXTRACTED]
- [[system_error]] - `imports` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[vector_44]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Core_Headers_and_Tests