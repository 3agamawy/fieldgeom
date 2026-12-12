---
source_file: "tests/determinism_test.cpp"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# determinism_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/determinism_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/determinism_test.cpp) · 250 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-06 · `9137e9217` · brep: faces with B-spline, hyperbola or parabola edges are evaluated
- 2026-12-05 · `1d9810745` · tests: the field is the same bits on every run, thread count and compiler

Opening comment:

```cpp
// P2 criterion 20 (docs/specs/P2.md): the same input gives the same bits, on every run, with any
// number of threads, and from both compilers. One digest per test model is stored in
// tests/data/determinism/field.txt. It is written by one compiler and checked by both. After a
// deliberate change of the numbers, run the tests once with FG_UPDATE_DIGESTS=1 and read the
// difference before committing it.
```

> [!abstract]- Full source (250 lines)
> ```cpp
> // P2 criterion 20 (docs/specs/P2.md): the same input gives the same bits, on every run, with any
> // number of threads, and from both compilers. One digest per test model is stored in
> // tests/data/determinism/field.txt. It is written by one compiler and checked by both. After a
> // deliberate change of the numbers, run the tests once with FG_UPDATE_DIGESTS=1 and read the
> // difference before committing it.
> #include <gtest/gtest.h>
>
> #include <bit>
> #include <cstdint>
> #include <cstdlib>
> #include <filesystem>
> #include <fstream>
> #include <iostream>
> #include <memory>
> #include <random>
> #include <span>
> #include <sstream>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/core/sha256.h"
> #include "fieldgeom/query/query.h"
>
> namespace {
>
> namespace fs = std::filesystem;
> using fg::api::Engine;
> using fg::api::JobState;
>
> constexpr int kPoints = 1500;
> constexpr std::uint64_t kSeed = 0x5eed'2d20;
>
> // Every kind of surface, a void, an inside edge, a fold, faces known only as boxes, gaps, inches,
> // assemblies placed both ways, and edges on B-spline curves, a hyperbola and a parabola, one of
> // them refused (criterion 35).
> const char* const kFiles[] = {
>     "cylinder_cross_hole.stp",
>     "cone_two_cuts.stp",
>     "sphere_bands.stp",
>     "sphere_bands_split_at_seam.stp",
>     "sphere_bands_degree_18.stp",
>     "box.stp",
>     "cylinder_seam.stp",
>     "cylinder_seamless.stp",
>     "sphere_seam.stp",
>     "sphere_vertex_loop.stp",
>     "torus.stp",
>     "cone_frustum.stp",
>     "cone_apex.stp",
>     "cone_bare_apex.stp",
>     "cylinder_cut.stp",
>     "cylinder_rounded.stp",
>     "bracket.stp",
>     "box_void.stp",
>     "sphere_cap.stp",
>     "wedge.stp",
>     "bracket_bspline.stp",
>     "box_displaced_vertex.stp",
>     "box_inch_displaced_vertex.stp",
>     "assembly_nauo.stp",
>     "assembly_mapped.stp",
> };
>
> bool update_wanted() {
> #ifdef _MSC_VER
> #pragma warning(push)
> #pragma warning(disable : 4996)  // getenv: read before any thread exists
> #endif
>   const char* const value = std::getenv("FG_UPDATE_DIGESTS");
> #ifdef _MSC_VER
> #pragma warning(pop)
> #endif
>   return value != nullptr && std::string(value) == "1";
> }
>
> // Numbers go into the digest byte by byte, lowest first, so that it does not depend on how the
> // machine stores them.
> void put(fg::Sha256& h, std::uint64_t v) {
>   std::uint8_t bytes[8];
>   for (int i = 0; i < 8; ++i) {
>     bytes[i] = static_cast<std::uint8_t>(v >> (8 * i));
>   }
>   h.update(bytes);
> }
> void put(fg::Sha256& h, double v) {
>   // Every "not a number" counts as the same one.
>   put(h, v == v ? std::bit_cast<std::uint64_t>(v) : std::uint64_t{0x7ff8'0000'0000'0000});
> }
> void put(fg::Sha256& h, const fg::Vec3& v) {
>   put(h, v.x);
>   put(h, v.y);
>   put(h, v.z);
> }
> void put(fg::Sha256& h, const fg::eval::PatchId& id) {
>   put(h, id.node());
>   put(h, std::uint64_t{id.face()});
>   put(h, std::uint64_t{id.instance()});
> }
> void put(fg::Sha256& h, fg::eval::Status s) { put(h, static_cast<std::uint64_t>(s)); }
>
> // Points in the box and around it, from the generator's own integers: no library decides how
> // they become numbers.
> std::vector<fg::Vec3> points_around(const fg::Box3& box, int count, std::uint64_t seed) {
>   std::mt19937_64 rng(seed);
>   const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>   const fg::Vec3 size = box.hi - box.lo;
>   const double more = 0.2 * std::max({size.x, size.y, size.z});
>   std::vector<fg::Vec3> out;
>   for (int i = 0; i < count; ++i) {
>     const double x = box.lo.x - more + unit() * (size.x + 2.0 * more);
>     const double y = box.lo.y - more + unit() * (size.y + 2.0 * more);
>     const double z = box.lo.z - more + unit() * (size.z + 2.0 * more);
>     out.push_back({x, y, z});
>   }
>   return out;
> }
>
> // The digest of what the engine says about one file: which solids it holds, every sample of a
> // batch of points, and the closest point at every sixteenth of them.
> std::string digest_of(const std::string& file, unsigned threads) {
>   fg::api::EngineConfig config;
>   config.threads = threads;
>   const auto engine = Engine::create(config);
>   const auto load = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/step/" + file);
>   if (load->wait() != JobState::Succeeded) {
>     return "not loaded: " + load->failure();
>   }
>   const std::shared_ptr<const fg::api::Scene> scene = load->scene();
>   if (scene == nullptr || scene->program == nullptr) {
>     return "no field";
>   }
>   const fg::Box3 box = scene->program->bounds;
>   if (!box.is_finite()) {
>     return "no box";
>   }
>   fg::Sha256 h;
>   for (const fg::api::SceneSolid& solid : scene->solids) {
>     h.update(solid.set->info().id);
>   }
>   const std::vector<fg::Vec3> points = points_around(box, kPoints, kSeed);
>   const auto job = engine->evaluate(scene, points);
>   if (job->wait() != JobState::Succeeded) {
>     return "not evaluated: " + job->failure();
>   }
>   const std::span<const fg::eval::Sample> samples = job->samples();
>   if (samples.size() != points.size()) {
>     return "samples are missing";
>   }
>   for (std::size_t i = 0; i < points.size(); ++i) {
>     const fg::eval::Sample& s = samples[i];
>     put(h, points[i]);
>     put(h, s.value);
>     put(h, s.error_bound);
>     put(h, s.gradient);
>     put(h, s.patch);
>     put(h, s.status);
>   }
>   for (std::size_t i = 0; i < points.size(); i += 16) {
>     const fg::query::Closest c = fg::query::closest_point(*scene->program, points[i]);
>     put(h, std::uint64_t{c.found ? 1U : 0U});
>     put(h, c.point);
>     put(h, c.point_error);
>     put(h, c.distance);
>     put(h, c.error_bound);
>     put(h, c.patch);
>     put(h, c.status);
>   }
>   return fg::to_hex(h.finish());
> }
>
> TEST(Determinism, TheFieldIsTheSameBitsOnEveryRunWithAnyThreadsAndFromBothCompilers) {
>   std::vector<std::string> now;
>   for (const char* file : kFiles) {
>     const std::string one = digest_of(file, 1);
>     EXPECT_EQ(one.size(), 64U) << file << ": " << one;
>     EXPECT_EQ(digest_of(file, 1), one) << file << ": two runs differ";
>     EXPECT_EQ(digest_of(file, 4), one) << file << ": four threads differ from one";
>     now.push_back(std::string(file) + " " + one);
>   }
>
>   const fs::path stored_at = fs::path(FG_TEST_DATA_DIR) / "determinism" / "field.txt";
>   if (update_wanted()) {
>     fs::create_directories(stored_at.parent_path());
>     std::ofstream out(stored_at, std::ios::binary);
>     for (const std::string& line : now) {
>       out << line << "\n";
>     }
>     return;
>   }
>   std::ifstream in(stored_at, std::ios::binary);
>   ASSERT_TRUE(in.good()) << "no stored digests: " << stored_at.string();
>   std::vector<std::string> stored;
>   for (std::string line; std::getline(in, line);) {
>     if (!line.empty() && line.back() == '\r') {
>       line.pop_back();
>     }
>     if (!line.empty()) {
>       stored.push_back(line);
>     }
>   }
>   ASSERT_EQ(stored.size(), now.size()) << "the stored digests are of another list of files";
>   // The field takes tan, sin and atan from the C library, and the libraries do not round them
>   // alike. Measured on 2026-12-11: for the angle of the cone in cone_two_cuts.stp the tan of the
>   // Windows library is one bit off the correctly rounded value, and the Linux build gives other
>   // bits for that one file. Its bits with glibc are stored beside the others, so that the Linux
>   // build still sees every change. The other files give the Windows bits there too.
>   int as_on_windows = 0;
> #if defined(__GLIBC__)
>   {
>     std::ifstream more(stored_at.parent_path() / "field_glibc.txt", std::ios::binary);
>     ASSERT_TRUE(more.good()) << "no stored digests for glibc";
>     for (std::string line; std::getline(more, line);) {
>       if (!line.empty() && line.back() == '\r') line.pop_back();
>       if (line.empty() || line[0] == '#') continue;
>       const std::string file = line.substr(0, line.find(' '));
>       bool found = false;
>       for (std::string& s : stored) {
>         if (s.substr(0, s.find(' ')) != file) continue;
>         as_on_windows -= 1;
>         s = line;
>         found = true;
>       }
>       EXPECT_TRUE(found) << "field_glibc.txt names a file that is not in the list: " << file;
>     }
>   }
> #endif
>   as_on_windows += static_cast<int>(stored.size());
>   int same = 0;
>   for (std::size_t i = 0; i < now.size(); ++i) {
>     EXPECT_EQ(now[i], stored[i]) << "not the stored bits";
>     same += now[i] == stored[i] ? 1 : 0;
>   }
> #if defined(__clang__)
>   const char* const compiler = "clang";
> #elif defined(_MSC_VER)
>   const char* const compiler = "MSVC";
> #else
>   const char* const compiler = "this compiler";
> #endif
>   std::cout << "[ measured ] " << same << " of " << now.size() << " models: " << kPoints
>             << " samples and " << (kPoints + 15) / 16
>             << " closest points each give the stored bits with " << compiler
>             << ", on two runs, with 1 and 4 threads\n";
>   std::cout << "[ measured ] " << as_on_windows << " of " << now.size()
>             << " models are held to the bits of the Windows build here\n";
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Criterion 35 passes the digests of five new models written by MSVC are what clang-cl computes]] - `references` [INFERRED]
- [[F14 determinism is checked against stored digests, written by one compiler and checked by both]] - `rationale_for` [INFERRED]
- [[Memory_5]] - `imports` [EXTRACTED]
- [[TEST()_38]] - `contains` [EXTRACTED]
- [[bit]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[digest_of()]] - `contains` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[filesystem]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[points_around()_1]] - `contains` [EXTRACTED]
- [[put()_2]] - `contains` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[sha256.h]] - `imports` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[update_wanted()_1]] - `contains` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344