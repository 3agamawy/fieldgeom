---
source_file: "tests/reader_fuzz_test.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# reader_fuzz_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/reader_fuzz_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_fuzz_test.cpp) · 125 lines

Recent commits:

- 2026-12-03 · `2e072c14` · P1: B-spline edge curves read as data, edges as polylines, extents
- 2026-12-03 · `02b021ff` · P1: 10,000 corrupted copies through the whole reader, and the crash they found

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// P1 pass criterion 2, second half: 10,000 randomly corrupted copies of valid files cause no
// crash and no hang. Each copy goes through the whole importer, checks included. The seed is
// fixed, so a failure can be repeated: the message names the file and the copy.
```

> [!abstract]- Full source (125 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // P1 pass criterion 2, second half: 10,000 randomly corrupted copies of valid files cause no
> // crash and no hang. Each copy goes through the whole importer, checks included. The seed is
> // fixed, so a failure can be repeated: the message names the file and the copy.
> #include <cstdint>
> #include <cstdio>
> #include <cstdlib>
> #include <fstream>
> #include <random>
> #include <sstream>
> #include <string>
> #include <vector>
>
> #include <gtest/gtest.h>
>
> #include "fieldgeom/brep/tessellate.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/io/importer.h"
> #include "fieldgeom/step/reader.h"
>
> namespace {
>
> constexpr std::uint64_t kSeed = 0x5EEDF1E1D6E0ull;
> constexpr int kCopies = 10000;
>
> std::string read_file(const std::string& name) {
>   std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/step/" + name, std::ios::binary);
>   std::ostringstream s;
>   s << in.rdbuf();
>   return s.str();
> }
>
> // Only raw outputs of the generator are used, so that both compilers corrupt the same way.
> std::size_t below(std::mt19937_64& rng, std::size_t n) { return n == 0 ? 0 : rng() % n; }
>
> void corrupt(std::string& text, std::mt19937_64& rng) {
>   static constexpr char kBytes[] = "#=(),;'.$*/\\ \n0123456789-+E.ABCDEFXYZ_\x01\x7F\xFF";
>   const std::size_t changes = 1 + below(rng, 8);
>   for (std::size_t c = 0; c < changes && !text.empty(); ++c) {
>     const std::size_t at = below(rng, text.size());
>     switch (below(rng, 6)) {
>       case 0:  // one byte becomes another
>         text[at] = kBytes[below(rng, sizeof kBytes - 1)];
>         break;
>       case 1:  // a stretch disappears
>         text.erase(at, 1 + below(rng, 40));
>         break;
>       case 2:  // bytes appear
>         text.insert(at, std::string(1 + below(rng, 4), kBytes[below(rng, sizeof kBytes - 1)]));
>         break;
>       case 3: {  // a stretch is repeated somewhere else
>         const std::string piece = text.substr(at, 1 + below(rng, 200));
>         text.insert(below(rng, text.size()), piece);
>         break;
>       }
>       case 4: {  // a reference points somewhere else
>         const std::size_t hash = text.find('#', at);
>         if (hash != std::string::npos && hash + 1 < text.size()) {
>           text[hash + 1] = static_cast<char>('0' + below(rng, 10));
>         }
>         break;
>       }
>       default:  // the file ends early
>         if (below(rng, 4) == 0) text.resize(at);
>         break;
>     }
>   }
> }
>
> TEST(ReaderFuzz, TenThousandCorruptedCopiesNeitherCrashNorHang) {
>   const char* const names[] = {
>       "box.stp",           "cylinder_seam.stp",   "sphere_vertex_loop.stp", "torus.stp",
>       "cone_apex.stp",     "bracket.stp",         "box_void.stp",           "box_inch.stp",
>       "assembly_nauo.stp", "assembly_mapped.stp", "box_bspline.stp"};
>   std::vector<std::string> originals;
>   for (const char* name : names) {
>     originals.push_back(read_file(name));
>     ASSERT_FALSE(originals.back().empty()) << name;
>   }
>   std::mt19937_64 rng(kSeed);
> #ifdef _MSC_VER
> #pragma warning(push)
> #pragma warning(disable : 4996)  // getenv: read once, before any thread exists
> #endif
>   const char* const trace = std::getenv("FG_FUZZ_TRACE");  // a file name
> #ifdef _MSC_VER
> #pragma warning(pop)
> #endif
>   std::uint64_t with_parts = 0;
>   std::uint64_t with_errors = 0;
>   for (int copy = 0; copy < kCopies; ++copy) {
>     const std::size_t which = static_cast<std::size_t>(copy) % originals.size();
>     std::string text = originals[which];
>     corrupt(text, rng);
>     if (trace) {  // to find a copy that crashes: its text is in the file when the crash comes
>       std::ofstream(trace, std::ios::binary) << text;
>       std::fprintf(stderr, "copy %d of %s\n", copy, names[which]);
>     }
>     const fg::io::ImportResult r = fg::step::read(text, names[which], fg::null_job_context());
>     const auto& a = r.accounting;
>     ASSERT_EQ(a.instances, a.used + a.ignored + a.reported) << names[which] << ", copy " << copy;
>     // What was read can be drawn and measured, and every number that comes out is finite.
>     for (const fg::io::Part& part : r.parts) {
>       for (const fg::brep::Solid& solid : part.model.solids) {
>         const fg::brep::Extent box = fg::brep::extent_of(part.model, solid, 0.05);
>         if (!box.valid) continue;
>         ASSERT_TRUE(fg::is_finite(box.min) && fg::is_finite(box.max))
>             << names[which] << ", copy " << copy;
>       }
>     }
>     with_parts += r.parts.empty() ? 0 : 1;
>     with_errors += r.diagnostics.has_errors() ? 1 : 0;
>   }
>   // Not a pass criterion: how the copies fared, for the report.
>   RecordProperty("copies", kCopies);
>   RecordProperty("copies_with_parts", static_cast<int>(with_parts));
>   RecordProperty("copies_with_errors", static_cast<int>(with_errors));
>   std::printf("[ fuzz     ] %d copies, %llu still gave a part, %llu reported an error\n", kCopies,
>               static_cast<unsigned long long>(with_parts),
>               static_cast<unsigned long long>(with_errors));
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[10,000 corrupted copies no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s]] - `references` [INFERRED]
- [[P1 criterion 2 damaged input (10,000 randomly corrupted copies, no crash and no hang)]] - `implements` [INFERRED]
- [[P1.3 damaged-input and random-corruption tests]] - `implements` [INFERRED]
- [[Rule 7 every reader is tested with damaged and randomly corrupted input]] - `implements` [INFERRED]
- [[TEST()_10]] - `contains` [EXTRACTED]
- [[below()]] - `contains` [EXTRACTED]
- [[corrupt()]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - `references` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[read_file()_3]] - `contains` [EXTRACTED]
- [[reader.h]] - `imports` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[string_67]] - `imports` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_70]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission