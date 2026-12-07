---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 40"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# bricks_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/bricks_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp) · 233 lines

Recent commits:

- 2026-12-07 · `91951d36` · bricks: built level by level in small steps, on the processor or on the graphics card
- 2026-12-07 · `e0c3e662` · bricks: one solid as float32 cells with a stated error, on the processor and on the graphics card

Opening comment:

```cpp
// Tests for the bricks of an imported solid (docs/specs/STEP4.md). The float32 answers are held
// against the float64 reference, which the tests of face_set_test.cpp hold against formulas,
// brute force and rays.
```

> [!abstract]- Full source (233 lines)
> ```cpp
> // Tests for the bricks of an imported solid (docs/specs/STEP4.md). The float32 answers are held
> // against the float64 reference, which the tests of face_set_test.cpp hold against formulas,
> // brute force and rays.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <cstring>
> #include <iostream>
> #include <iterator>
> #include <memory>
> #include <random>
> #include <string>
> #include <thread>
> #include <vector>
>
> #include "brep_support.h"
> #include "fieldgeom/brep/bricks.h"
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/gpu/brick_engine.h"
>
> namespace {
>
> using fg::Vec3;
> using fg::brep::Bricks;
> using fg::brep::FaceSet;
> using fg::brep::FaceSetSample;
> namespace brick = fg::brep::brick;
> using namespace fg::test;
>
> constexpr std::uint64_t kSeed = 0x5eed'b41c;
>
> struct Tally {
>   std::size_t points = 0;
>   std::size_t redone = 0;
>   std::size_t unknown = 0;
>   std::size_t wrong = 0;
>   double used = 0.0;         // the largest part of a stated bound that was needed
>   double worst_error = 0.0;  // the largest difference from the reference, in mm
>   double worst_bound = 0.0;  // the largest bound stated, in mm
> };
>
> // Every certified answer lies within its stated bound of the reference, has the right side, and
> // names a face that is as near as the nearest one.
> Tally compare(const std::string& name, const Bricks& b, const std::vector<Vec3>& points) {
>   std::vector<brick::Answer> got(points.size());
>   evaluate(b, points, got, std::max(1U, std::thread::hardware_concurrency()));
>   Tally t;
>   t.points = points.size();
>   for (std::size_t i = 0; i < points.size(); ++i) {
>     const brick::Answer& a = got[i];
>     if (a.state == brick::kAskReference) {
>       ++t.redone;
>       continue;
>     }
>     const FaceSetSample s = b.set->eval(points[i]);
>     const auto fail = [&](const std::string& what) {
>       if (++t.wrong <= 5) {
>         ADD_FAILURE() << name << " at (" << points[i].x << ", " << points[i].y << ", "
>                       << points[i].z << "): " << what << ". Bricks " << a.value << " +- " << a.bound
>                       << " face " << a.face << ", reference [" << s.value.lo() << ", "
>                       << s.value.hi() << "] face " << s.face;
>       }
>     };
>     if (a.state == brick::kUnknown) {
>       ++t.unknown;
>       if (s.lower_ok && s.upper_ok) {
>         fail("the reference knows this point");
>       }
>       continue;
>     }
>     if (!s.lower_ok || !s.upper_ok) {
>       fail("the reference does not know this point");
>       continue;
>     }
>     // What the reference adds for the gaps of the file is the same on both sides.
>     const double own = std::max(0.0, s.value.rad() - b.slack);
>     const double off = std::fabs(static_cast<double>(a.value) - s.value.mid());
>     const bool one_sided = s.sign_by == fg::brep::SignBy::Surface;
>     const double size_off =
>         std::fabs(std::fabs(static_cast<double>(a.value)) -
>                   (one_sided ? std::max(0.0, s.value.hi() - b.slack) : std::fabs(s.value.mid())));
>     const double error = one_sided ? size_off : off;
>     t.worst_error = std::max(t.worst_error, error);
>     t.worst_bound = std::max(t.worst_bound, static_cast<double>(a.bound));
>     t.used = std::max(t.used, error / a.bound);
>     if (error > a.bound + own) {
>       fail("outside the stated bound by " + std::to_string(error - a.bound));
>     }
>     const double length = std::hypot(a.gx, a.gy, a.gz);
>     if (!(std::fabs(length - 1.0) < 1e-4)) {
>       fail("the gradient is not a unit vector");
>     }
>   }
>   return t;
> }
>
> std::vector<Vec3> points_of(const Bricks& b, std::mt19937_64& rng, int count) {
>   const fg::Box3 box = b.set->info().bounds;
>   const Vec3 size = box.hi - box.lo;
>   const double more = 0.2 * std::max({size.x, size.y, size.z});
>   const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>   std::vector<Vec3> out;
>   for (int i = 0; i < count; ++i) {
>     Vec3 p{box.lo.x - more + unit() * (size.x + 2.0 * more),
>            box.lo.y - more + unit() * (size.y + 2.0 * more),
>            box.lo.z - more + unit() * (size.z + 2.0 * more)};
>     if (i % 2 == 1) {
>       // Pulled to the surface, to within a distance between a tenth of the part and a nanometre.
>       const FaceSetSample s = b.set->eval(p);
>       if (s.has_closest) {
>         const Vec3 at = s.closest.mid();
>         const double near = more * std::pow(10.0, -8.0 * unit());
>         p = at + near * Vec3{2.0 * unit() - 1.0, 2.0 * unit() - 1.0, 2.0 * unit() - 1.0};
>       }
>     }
>     out.push_back(p);
>   }
>   return out;
> }
>
> void report(const std::string& name, const Bricks& b, const Tally& t) {
>   std::cout << "[ measured ] " << name << ": " << b.cells.size() << " cells, "
>             << b.bytes() / 1048576.0 << " MB, " << 100.0 * t.redone / t.points << "% redone, "
>             << 100.0 * t.unknown / t.points << "% unknown, largest error " << t.worst_error
>             << " mm, largest bound " << t.worst_bound << " mm, used " << t.used << "\n";
> }
>
> const char* const kModels[] = {"box.stp",
>                                "cylinder_seam.stp",
>                                "cylinder_seamless.stp",
>                                "sphere_seam.stp",
>                                "sphere_vertex_loop.stp",
>                                "torus.stp",
>                                "cone_frustum.stp",
>                                "cone_apex.stp",
>                                "cone_bare_apex.stp",
>                                "cylinder_cut.stp",
>                                "cylinder_rounded.stp",
>                                "bracket.stp",
>                                "box_void.stp",
>                                "sphere_cap.stp",
>                                "wedge.stp",
>                                "bracket_bspline.stp",
>                                "cylinder_cross_hole.stp",
>                                "torus_piece.stp",
>                                "sphere_bands.stp"};
>
> std::shared_ptr<const Bricks> bricks_of(const char* file) {
>   const fg::io::ImportResult r = import_step(file);
>   if (r.parts.size() != 1U) {
>     return nullptr;
>   }
>   fg::Diagnostics diagnostics;
>   const auto set = FaceSet::build(r.parts[0].model, 0,
>                                   r.parts[0].check.solids.at(0).measured_tolerance, diagnostics);
>   fg::brep::BrickOptions options;
>   options.threads = std::max(1U, std::thread::hardware_concurrency());
>   return build_bricks(set, options);
> }
>
> TEST(Bricks, EveryAnswerIsWithinItsBoundOfTheReference) {
>   for (const char* file : kModels) {
>     const auto bricks = bricks_of(file);
>     ASSERT_NE(bricks, nullptr) << file;
>     std::mt19937_64 rng(kSeed);
>     const Tally t = compare(file, *bricks, points_of(*bricks, rng, full_tier() ? 200000 : 10000));
>     report(file, *bricks, t);
>     EXPECT_EQ(t.wrong, 0U) << file;
>     EXPECT_LE(t.worst_bound, 1e-3) << file;
>   }
> }
>
> // The graphics card runs the same kernel and gives the same bits, answer for answer. Skipped on a
> // computer without one, and in a build without the CUDA toolkit.
> TEST(Bricks, TheGraphicsCardGivesTheSameBits) {
>   std::size_t points_in_all = 0;
>   for (const char* file : kModels) {
>     const auto bricks = bricks_of(file);
>     ASSERT_NE(bricks, nullptr) << file;
>     std::string why;
>     const auto card = fg::gpu::BrickEngine::create(*bricks, why);
>     if (card == nullptr) {
>       GTEST_SKIP() << "no graphics card: " << why;
>     }
>     std::mt19937_64 rng(kSeed + 1);
>     const std::vector<Vec3> points = points_of(*bricks, rng, full_tier() ? 200000 : 20000);
>     std::vector<brick::Answer> here(points.size());
>     std::vector<brick::Answer> there(points.size());
>     evaluate(*bricks, points, here, std::max(1U, std::thread::hardware_concurrency()));
>     fg::gpu::BrickTimes times;
>     ASSERT_TRUE(card->evaluate(points, there, times, why)) << file << ": " << why;
>     std::size_t different = 0;
>     for (std::size_t i = 0; i < points.size(); ++i) {
>       different += std::memcmp(&here[i], &there[i], sizeof(brick::Answer)) != 0 ? 1 : 0;
>     }
>     EXPECT_EQ(different, 0U) << file;
>     points_in_all += points.size();
>   }
>   std::cout << "[ measured ] the graphics card and the processor give the same bits at "
>             << points_in_all << " points of " << std::size(kModels) << " parts\n";
> }
>
> // The card also builds the bricks, with the same steps and the same bits.
> TEST(Bricks, TheGraphicsCardBuildsTheSameBricks) {
>   std::size_t cells = 0;
>   for (const char* file : kModels) {
>     const auto here = bricks_of(file);
>     ASSERT_NE(here, nullptr) << file;
>     const auto tables = brick_tables(*here->set, {});
>     std::string why;
>     double seconds = 0.0;
>     const auto card = fg::gpu::BrickEngine::build(*tables, seconds, why);
>     if (card == nullptr) {
>       GTEST_SKIP() << "no graphics card: " << why;
>     }
>     Bricks there;
>     ASSERT_TRUE(card->copy(there, why)) << file << ": " << why;
>     const auto same = [](const auto& a, const auto& b) {
>       return a.size() == b.size() && std::memcmp(a.data(), b.data(), a.size() * sizeof(a[0])) == 0;
>     };
>     EXPECT_TRUE(same(here->grid, there.grid)) << file;
>     EXPECT_TRUE(same(here->nodes, there.nodes)) << file;
>     EXPECT_TRUE(same(here->cells, there.cells)) << file;
>     EXPECT_TRUE(same(here->words, there.words)) << file;
>     cells += here->cells.size();
>   }
>   std::cout << "[ measured ] the graphics card and the processor build the same bits: " << cells
>             << " cells of " << std::size(kModels) << " parts\n";
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[TEST()_10]] - `contains` [EXTRACTED]
- [[Tally_2]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[bricks_of()]] - `contains` [EXTRACTED]
- [[check_2]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[compare()]] - `contains` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[iterator]] - `imports` [EXTRACTED]
- [[memory_1]] - `imports` [EXTRACTED]
- [[points_of()]] - `contains` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[report()]] - `contains` [EXTRACTED]
- [[string_74]] - `imports` [EXTRACTED]
- [[thread_2]] - `imports` [EXTRACTED]
- [[vector_79]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40