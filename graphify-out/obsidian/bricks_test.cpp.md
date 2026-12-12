---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# bricks_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/bricks_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp) · 869 lines

Recent commits:

- 2026-12-10 · `fac9377f3` · bricks check: take off the gaps that the reference really added
- 2026-12-10 · `bf23d964c` · GPU: building the bricks takes half the memory it took
- 2026-12-10 · `885821cf0` · bricks: a point the placed solids do not settle together is not called outside
- 2026-12-09 · `03d2f4833` · bricks: buffers grow by an eighth more than they need, and the bits of the test parts are kept
- 2026-12-09 · `7a4fac69d` · Take the bricks to the GPU a part of space at a time
- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once
- 2026-12-07 · `0d12a35c9` · Tests: a file with gaps goes through the GPU tests
- 2026-12-07 · `ff1c3f2cb` · Tests: a limit on leftover points, and a solid inside another
- 2026-12-07 · `7bd63ef99` · bricks: several solids answered as one, and a second look in float64
- 2026-12-07 · `c74b6f08b` · gpu: scores of simulated motions, worked out on one or several cards
- and 2 earlier

Opening comment:

```cpp
// Tests for the bricks of an imported solid (docs/specs/STEP4.md). The float32 answers are held
// against the float64 reference, which the tests of face_set_test.cpp hold against formulas,
// brute force and rays.
```

> [!abstract]- Full source (869 lines)
> ```cpp
> // Tests for the bricks of an imported solid (docs/specs/STEP4.md). The float32 answers are held
> // against the float64 reference, which the tests of face_set_test.cpp hold against formulas,
> // brute force and rays.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <cstdlib>
> #include <cstring>
> #include <fstream>
> #include <iostream>
> #include <iterator>
> #include <memory>
> #include <random>
> #include <sstream>
> #include <string>
> #include <thread>
> #include <vector>
>
> #include "brep_support.h"
> #include "fieldgeom/brep/brick_score.h"
> #include "fieldgeom/brep/bricks.h"
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/core/sha256.h"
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
>   std::size_t in_gaps = 0;   // off by more than the bound, and by no more than the file's gaps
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
>     // Where a face that is not evaluated is just as near, the reference says nothing. The distance
>     // is known all the same, as long as that face is not nearer by more than the bound.
>     if ((!s.lower_ok || !s.upper_ok) &&
>         !(b.set->unevaluated(points[i]) >= std::fabs(a.value) - a.bound)) {
>       fail("the reference does not know this point");
>       continue;
>     }
>     // What the reference adds for the gaps of the file (s.gaps: those of the faces near the point)
>     // is the same on both sides. Of a point that those gaps put on the surface it gives the
>     // largest distance only.
>     const bool one_sided = s.sign_by == fg::brep::SignBy::Surface;
>     const double own = one_sided ? 0.0 : std::max(0.0, s.value.rad() - s.gaps);
>     const double off = std::fabs(static_cast<double>(a.value) - s.value.mid());
>     const double size_off =
>         std::fabs(std::fabs(static_cast<double>(a.value)) -
>                   (one_sided ? std::max(0.0, s.value.hi() - s.gaps) : std::fabs(s.value.mid())));
>     const double error = one_sided ? size_off : off;
>     // Where the edges of a file miss each other, a spot as small as the gap is inside a face by
>     // one rule and outside it by another. The two may then differ by what the gaps allow.
>     if (b.slack > 1e-9 && error > a.bound + own && error <= a.bound + own + b.slack) {
>       ++t.in_gaps;
>       continue;
>     }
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
> const char* const kModels[] = {"box.stp", "cylinder_seam.stp", "cylinder_seamless.stp",
>                                "sphere_seam.stp", "sphere_vertex_loop.stp", "torus.stp",
>                                "cone_frustum.stp", "cone_apex.stp", "cone_bare_apex.stp",
>                                "cylinder_cut.stp", "cylinder_rounded.stp", "bracket.stp",
>                                "box_void.stp", "sphere_cap.stp", "wedge.stp", "bracket_bspline.stp",
>                                "cylinder_cross_hole.stp", "torus_piece.stp", "sphere_bands.stp",
>                                // A corner 0.01 mm off its three edges: the one file here with
>                                // gaps. Every bound holds them on top.
>                                "box_displaced_vertex.stp"};
>
> std::shared_ptr<const Bricks> bricks_of(const char* file, fg::brep::BrickOptions options = {}) {
>   const fg::io::ImportResult r = import_step(file);
>   if (r.parts.size() != 1U) {
>     return nullptr;
>   }
>   fg::Diagnostics diagnostics;
>   const auto set = FaceSet::build(r.parts[0].model, 0,
>                                   r.parts[0].check.solids.at(0).measured_tolerance, diagnostics);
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
>     EXPECT_LE(t.in_gaps, t.points / 1000) << file;
>     EXPECT_LE(t.worst_bound, 1e-3) << file;
>   }
> }
>
> // Where float32 cannot tell whether a foot is inside its face, float64 is asked (brick_fine.h).
> // Only those points, held against the reference.
> TEST(Bricks, TheSecondLookIsRight) {
>   std::size_t asked = 0;
>   std::size_t told = 0;
>   double used = 0.0;
>   for (const char* file : kModels) {
>     const auto b = bricks_of(file);
>     ASSERT_NE(b, nullptr) << file;
>     const brick::View view = b->view();
>     std::mt19937_64 rng(kSeed + 8);
>     std::vector<Vec3> again;
>     for (const Vec3& p : points_of(*b, rng, full_tier() ? 400000 : 40000)) {
>       if (may_look_again(view, lookup(view, p.x, p.y, p.z))) {
>         again.push_back(p);
>       }
>     }
>     if (again.empty()) {
>       continue;
>     }
>     const Tally t = compare(file, *b, again);
>     EXPECT_EQ(t.wrong, 0U) << file;
>     asked += t.points;
>     told += t.points - t.redone;
>     used = std::max(used, t.used);
>   }
>   EXPECT_GT(told, 0U);
>   std::cout << "[ measured ] a second look at " << asked << " points answered " << told
>             << ", and used " << used << " of the stated bound\n";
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
> // A card that cannot hold all the bricks takes them a part of the cube at a time
> // (plans/VIEWER_FIXES.md, item 4). A part answers its points with the bits of the whole. A point
> // whose walk to a known side leaves the part is left to the whole: never answered otherwise.
> TEST(Bricks, APartOfTheCubeAnswersWithTheBitsOfTheWhole) {
>   const unsigned threads = std::max(1U, std::thread::hardware_concurrency());
>   std::size_t points = 0;
>   std::size_t same = 0;
>   std::size_t left = 0;
>   for (const char* file : {"bracket.stp", "cylinder_cut.stp", "bracket_bspline.stp", "torus.stp",
>                            "box_void.stp", "cone_apex.stp", "box_displaced_vertex.stp"}) {
>     const auto whole = bricks_of(file);
>     ASSERT_NE(whole, nullptr) << file;
>     std::mt19937_64 rng(kSeed + 9);
>     const std::vector<Vec3> at = points_of(*whole, rng, full_tier() ? 100000 : 10000);
>     std::vector<brick::Answer> want(at.size());
>     evaluate(*whole, at, want, threads);
>     for (int level = 1; level <= 2; ++level) {
>       const std::vector<Bricks> parts = fg::brep::split_bricks(*whole, level);
>       ASSERT_EQ(parts.size(), std::size_t{1} << (3 * level)) << file;
>       std::vector<std::vector<std::size_t>> of(parts.size());
>       for (std::size_t i = 0; i < at.size(); ++i) {
>         const std::int64_t k = fg::brep::part_of(*whole, level, at[i]);
>         if (k < 0) {
>           EXPECT_EQ(want[i].state, brick::kAskReference) << file << ": outside the cube";
>           continue;
>         }
>         of[static_cast<std::size_t>(k)].push_back(i);
>       }
>       for (std::size_t k = 0; k < parts.size(); ++k) {
>         std::vector<Vec3> here;
>         for (const std::size_t i : of[k]) {
>           here.push_back(at[i]);
>         }
>         std::vector<brick::Answer> got(here.size());
>         evaluate(parts[k], here, got, threads);
>         for (std::size_t j = 0; j < here.size(); ++j) {
>           const brick::Answer& w = want[of[k][j]];
>           ++points;
>           if (std::memcmp(&got[j], &w, sizeof(brick::Answer)) == 0) {
>             ++same;
>             continue;
>           }
>           ++left;
>           EXPECT_EQ(got[j].state, brick::kAskReference)
>               << file << ", level " << level << ", part " << k << ": " << got[j].value << " +- "
>               << got[j].bound << " against " << w.value << " +- " << w.bound;
>         }
>       }
>     }
>   }
>   std::cout << "[ measured ] parts of the cube gave the bits of the whole at " << same << " of "
>             << points << " points, and left " << left << " to the whole\n";
>   EXPECT_GT(same, 0U);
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
> // Building takes little more of the GPU's memory than the bricks do in the end: they grow where
> // they are, never the old beside the new (plans/P6.md, item 3).
> TEST(Bricks, BuildingOnTheGpuTakesLittleMoreThanTheBricks) {
>   const auto coarse = bricks_of("bracket.stp");
>   ASSERT_NE(coarse, nullptr);
>   fg::brep::BrickOptions fine;
>   fine.worth = 4e-10;  // far more bricks than the part needs
>   const auto tables = brick_tables(*coarse->set, fine);
>   std::string why;
>   double seconds = 0.0;
>   const auto free = fg::gpu::BrickEngine::build(*tables, seconds, why);
>   if (fg::gpu::devices() == 0) {
>     GTEST_SKIP() << "no GPU: " << why;
>   }
>   ASSERT_NE(free, nullptr) << why;
>   const std::size_t kept = free->bytes() >> 20;
>   ASSERT_GT(kept, 150U) << "too small to tell";
>   const std::size_t limit = 400;
>   const auto tight = fg::gpu::BrickEngine::build(*tables, seconds, why, 0, limit << 20);
>   ASSERT_NE(tight, nullptr) << why << ": " << kept << " MB of bricks in " << limit;
>   Bricks one;
>   Bricks two;
>   ASSERT_TRUE(free->copy(one, why)) << why;
>   ASSERT_TRUE(tight->copy(two, why)) << why;
>   EXPECT_TRUE(one.grid == two.grid && one.nodes == two.nodes);
>   EXPECT_EQ(one.cells.size(), two.cells.size());
>   ASSERT_EQ(one.words.size(), two.words.size());
>   EXPECT_EQ(std::memcmp(one.words.data(), two.words.data(), 4 * one.words.size()), 0);
>   std::cout << "[ measured ] " << kept << " MB of bricks were built in " << limit
>             << " MB of the GPU\n";
> }
>
> // The bricks of the test parts stay the same bits when the way they are built changes (plans/P6.md,
> // item 3): their digests are kept in tests/data/bricks/digests.txt. FG_UPDATE_BRICKS=1 writes
> // them anew; the diff must then be read and explained.
> TEST(Bricks, TheBricksOfTheTestPartsAreTheBitsKept) {
>   const std::string path = std::string(FG_TEST_DATA_DIR) + "/bricks/digests.txt";
>   std::ostringstream now;
>   for (const char* file : kModels) {
>     const auto b = bricks_of(file);
>     ASSERT_NE(b, nullptr) << file;
>     fg::Sha256 hash;
>     const auto add = [&hash](const auto& v) {
>       hash.update({reinterpret_cast<const std::uint8_t*>(v.data()), v.size() * sizeof(v[0])});
>     };
>     add(b->grid);
>     add(b->nodes);
>     add(b->cells);
>     add(b->words);
>     now << file << " " << fg::to_hex(hash.finish()) << "\n";
>   }
> #ifdef _MSC_VER
> #pragma warning(push)
> #pragma warning(disable : 4996)  // getenv: read here only, never written
> #endif
>   const char* update = std::getenv("FG_UPDATE_BRICKS");
> #ifdef _MSC_VER
> #pragma warning(pop)
> #endif
>   if (update != nullptr && std::string(update) == "1") {
>     std::ofstream(path, std::ios::binary) << now.str();
>     GTEST_SKIP() << "written anew: " << path;
>   }
>   std::ifstream in(path, std::ios::binary);
>   ASSERT_TRUE(in) << "no " << path << ": run once with FG_UPDATE_BRICKS=1";
>   const std::string kept{std::istreambuf_iterator<char>(in), {}};
>   EXPECT_EQ(now.str(), kept);
> }
>
> // A tool with a holder: a ball-nosed tip, a shank and a thick part above it.
> std::vector<brick::Ball> tool(float size) {
>   std::vector<brick::Ball> out;
>   for (int i = 0; i < 8; ++i) {
>     out.push_back({0.0F, 0.0F, 0.05F * size * (1.0F + static_cast<float>(i)), 0.05F * size});
>   }
>   for (int i = 0; i < 4; ++i) {
>     out.push_back({0.02F * size * static_cast<float>(i), 0.0F, 0.6F * size, 0.12F * size});
>   }
>   return out;
> }
>
> struct Motion {
>   std::vector<brick::Ball> body;
>   std::vector<brick::Pose> poses;
>   std::size_t runs = 0;
> };
>
> // Runs that start near the surface and move and turn in small steps.
> Motion motion_of(const Bricks& b, std::uint64_t seed, std::size_t runs, int steps) {
>   const fg::Box3 box = b.set->info().bounds;
>   const double size = norm(box.hi - box.lo);
>   std::mt19937_64 rng(seed);
>   const auto any = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0; };
>   Motion m;
>   m.runs = runs;
>   m.body = tool(static_cast<float>(size));
>   const std::vector<Vec3> starts = points_of(b, rng, static_cast<int>(runs));
>   for (std::size_t r = 0; r < runs; ++r) {
>     const Vec3 way = (0.002 * size) * Vec3{any(), any(), any()};
>     double turn[4] = {any(), any(), any(), any()};
>     const double spin[4] = {0.02 * any(), 0.02 * any(), 0.02 * any(), 0.02 * any()};
>     for (int i = 0; i < steps; ++i) {
>       const Vec3 at = starts[r] + static_cast<double>(i) * way;
>       brick::Pose p{at.x, at.y, at.z, {}, static_cast<std::uint32_t>(r), 0};
>       for (int k = 0; k < 4; ++k) {
>         turn[k] += spin[k];
>         p.turn[k] = static_cast<float>(turn[k]);
>       }
>       m.poses.push_back(p);
>     }
>   }
>   return m;
> }
>
> constexpr float kTolerance = 0.01F;
>
> // A group of solids in their places, some of them touching, crossing or inside another.
> struct Group {
>   const char* name;
>   struct One {
>     const char* file;
>     Vec3 at;
>     Vec3 turn;  // a rotation vector, in radians
>   };
>   std::vector<One> solids;
>   // Of the points, at most this share may be left to the reference. Without a limit a kernel
>   // that answered nothing would pass.
>   double most_left = 0.15;
> };
> fg::Frame3 frame(const Group::One& o) {
>   fg::Frame3 f;
>   f.origin = o.at;
>   const double angle = norm(o.turn);
>   if (angle > 0.0) {
>     const Vec3 k = o.turn / angle;
>     const auto turned = [&](Vec3 v) {
>       return std::cos(angle) * v + std::sin(angle) * cross(k, v) +
>              ((1.0 - std::cos(angle)) * dot(k, v)) * k;
>     };
>     f.x = turned({1.0, 0.0, 0.0});
>     f.z = turned({0.0, 0.0, 1.0});
>     f.y = cross(f.z, f.x);
>   }
>   return f;
> }
>
> // The solids of a group, on the processor.
> struct Standing {
>   std::vector<std::shared_ptr<const Bricks>> bricks;  // one for each file
>   std::vector<brick::Placed> placed;
>   std::vector<fg::brep::Stand> stands;
>   std::vector<fg::gpu::Place> places;
>   std::vector<Vec3> points;  // near the solids, and near where they meet
>   double slack = 0.0;
> };
> Standing stand(const Group& group, std::uint64_t seed, int count) {
>   Standing s;
>   std::vector<std::string> files;
>   std::mt19937_64 rng(seed);
>   for (const Group::One& one : group.solids) {
>     std::size_t k = 0;
>     while (k < files.size() && files[k] != one.file) {
>       ++k;
>     }
>     if (k == files.size()) {
>       files.emplace_back(one.file);
>       s.bricks.push_back(bricks_of(one.file, fg::brep::motion_options()));
>     }
>     const Bricks& b = *s.bricks[k];
>     const fg::Frame3 at = frame(one);
>     s.placed.push_back(brick::placed(b.view(), at, b.set->info().bounds));
>     s.stands.push_back({b.set.get(), at});
>     s.places.push_back({static_cast<std::uint32_t>(k), at, b.set->info().bounds});
>     s.slack = std::max(s.slack, static_cast<double>(b.slack));
>     for (const Vec3& p : points_of(b, rng, count)) {
>       s.points.push_back(to_world(at, p));
>     }
>   }
>   return s;
> }
> std::vector<Group> groups() {
>   // box.stp goes from its own corner; the second one stands against a side of the first.
>   const auto box = bricks_of("box.stp");
>   const Vec3 size = box->set->info().bounds.hi - box->set->info().bounds.lo;
>   const double big = norm(size);
>   return {
>       {"apart", {{"bracket.stp", {}, {}}, {"torus.stp", {3.0 * big, big, 0.0}, {0.3, 0.2, -0.5}}}},
>       {"touching", {{"box.stp", {}, {}}, {"box.stp", {size.x, 0.0, 0.0}, {}}}},
>       {"almost touching", {{"box.stp", {}, {}}, {"box.stp", {size.x + 1e-5, 0.0, 0.0}, {}}}},
>       {"the same twice", {{"box.stp", {}, {}}, {"box.stp", {}, {}}}, 0.6},
>       {"crossing", {{"box.stp", {}, {}}, {"box.stp", 0.4 * size, {0.4, -0.7, 0.2}}}},
>       // wedge.stp is 8 x 20 x 4 mm and lies wholly in the material of the box, 4 mm from its
>       // nearest side. Every point near it is inside the box and near another solid.
>       {"one in another", {{"box.stp", {}, {}}, {"wedge.stp", {10.0, 5.0, 4.0}, {}}}, 0.5},
>       {"many",
>        {{"bracket.stp", {}, {}},
>         {"cylinder_cut.stp", {0.3 * big, 0.0, 0.0}, {1.0, 0.0, 0.3}},
>         {"box_void.stp", {0.0, 0.8 * big, 0.0}, {0.0, 0.4, 0.0}},
>         {"sphere_seam.stp", {0.1 * big, 0.8 * big, 0.1 * big}, {}},
>         {"box.stp", {-big, 0.0, 0.2 * big}, {0.0, 0.0, 0.8}},
>         {"box.stp", {-big, -big, 0.2 * big}, {0.0, 0.3, 0.8}}}},
>   };
> }
>
> // Several solids are answered as one, with the same bits on the card and on the processor, and a
> // certified answer is true of them all: it has their side and no surface of the whole is nearer.
> TEST(Bricks, SeveralSolidsAreAnsweredAsOne) {
>   for (const Group& group : groups()) {
>     const Standing s = stand(group, kSeed + 5, full_tier() ? 40000 : 4000);
>     std::vector<brick::Answer> here(s.points.size());
>     fg::brep::evaluate(s.placed, s.points, here, 8);
>     std::size_t left = 0;
>     std::size_t wrong = 0;
>     double worst_bound = 0.0;
>     for (std::size_t i = 0; i < s.points.size(); ++i) {
>       const brick::Answer& a = here[i];
>       if (a.state != brick::kCertified) {
>         ++left;
>         continue;
>       }
>       worst_bound = std::max(worst_bound, static_cast<double>(a.bound));
>       double least = 1e30;  // of the signed distances
>       double near = 1e30;   // of the distances to a surface
>       int inside = 0;       // of how many solids it is certainly inside
>       for (const fg::brep::Stand& one : s.stands) {
>         const FaceSetSample f = one.set->eval(to_local(one.at, s.points[i]));
>         ASSERT_TRUE(f.lower_ok && f.upper_ok) << group.name;
>         least = std::min(least, f.value.mid());
>         near = std::min(near, std::fabs(f.value.mid()));
>         inside += f.value.hi() < 0.0 ? 1 : 0;
>       }
>       const double allowed = a.bound + s.slack + 1e-9;
>       // Outside, or inside of one solid with no other as near.
>       const bool good = std::fabs(a.value - least) <= allowed &&
>                         (a.value > 0.0F ? inside == 0 || least > -allowed
>                                         : inside <= 1 && near >= std::fabs(a.value) - allowed) &&
>                         std::fabs(std::hypot(a.gx, a.gy, a.gz) - 1.0) < 1e-4 &&
>                         a.solid < s.stands.size();
>       if (!good && ++wrong <= 5) {
>         ADD_FAILURE() << group.name << ": " << a.value << " +- " << a.bound << " at ("
>                       << s.points[i].x << ", " << s.points[i].y << ", " << s.points[i].z
>                       << "), the solids say " << least << ", inside " << inside;
>       }
>     }
>     EXPECT_EQ(wrong, 0U) << group.name;
>     EXPECT_LE(worst_bound, 1.1e-3) << group.name;
>     EXPECT_LE(static_cast<double>(left), group.most_left * static_cast<double>(s.points.size()))
>         << group.name;
>     std::cout << "[ measured ] " << group.name << ": " << s.points.size() << " points, "
>               << 100.0 * static_cast<double>(left) / static_cast<double>(s.points.size())
>               << "% left to the reference, largest bound " << worst_bound << " mm\n";
>
>     std::string why;
>     std::vector<std::shared_ptr<fg::gpu::BrickEngine>> solids;
>     for (const auto& b : s.bricks) {
>       solids.push_back(fg::gpu::BrickEngine::create(*b, why));
>       if (solids.back() == nullptr) {
>         GTEST_SKIP() << "no graphics card: " << why;
>       }
>     }
>     const auto card = fg::gpu::BrickEngine::join(solids, s.places, why);
>     ASSERT_NE(card, nullptr) << why;
>     std::vector<brick::Answer> there(s.points.size());
>     fg::gpu::BrickTimes times;
>     ASSERT_TRUE(card->evaluate(s.points, there, times, why)) << why;
>     EXPECT_EQ(std::memcmp(here.data(), there.data(), here.size() * sizeof(brick::Answer)), 0)
>         << group.name;
>   }
> }
>
> // A point that several solids do not settle together is left with that reason. It is called outside
> // the cube only when it lies outside the cube of every solid.
> TEST(Bricks, APointTheSolidsDoNotSettleTogetherIsNotCalledOutside) {
>   for (const Group& group : groups()) {
>     const Standing s = stand(group, kSeed + 5, 4000);
>     std::vector<brick::Answer> here(s.points.size());
>     fg::brep::evaluate(s.placed, s.points, here, 8);
>     std::size_t outside = 0;
>     std::size_t together = 0;
>     std::size_t wrong = 0;
>     for (std::size_t i = 0; i < s.points.size(); ++i) {
>       const brick::Answer& a = here[i];
>       if (a.state != brick::kAskReference) {
>         continue;
>       }
>       bool in_a_cube = false;
>       for (const brick::Placed& one : s.placed) {
>         double q[3];
>         brick::into(one, s.points[i].x, s.points[i].y, s.points[i].z, q);
>         in_a_cube = in_a_cube || brick::cell_at(one.view, q[0], q[1], q[2]) != brick::kNoCell;
>       }
>       outside += a.face == brick::kOutsideCube ? 1 : 0;
>       together += a.face == brick::kTogether ? 1 : 0;
>       if ((a.face == brick::kOutsideCube) == in_a_cube && ++wrong <= 5) {
>         ADD_FAILURE() << group.name << ": left as " << a.face << " at (" << s.points[i].x << ", "
>                       << s.points[i].y << ", " << s.points[i].z << "), in a cube " << in_a_cube;
>       }
>     }
>     EXPECT_EQ(wrong, 0U) << group.name;
>     std::cout << "[ measured ] " << group.name << ": " << outside << " outside every cube, "
>               << together << " not settled together, of " << s.points.size() << "\n";
>   }
> }
>
> // A tool against several solids, a part and its fixture: the least clearance to any of them.
> TEST(Bricks, SeveralSolidsAreScoredAsOne) {
>   for (const Group& group : groups()) {
>     const Standing s = stand(group, kSeed + 6, 60);
>     Motion m = motion_of(*s.bricks[0], kSeed + 7, s.points.size(), 20);
>     for (brick::Pose& p : m.poses) {  // the runs start near all of them
>       const Vec3 more = s.points[p.run] - s.points[p.run % 60];
>       p.x += more.x;
>       p.y += more.y;
>       p.z += more.z;
>     }
>     ASSERT_EQ(fg::brep::check_poses(m.body, m.poses, m.runs), "");
>     std::vector<brick::Score> here(m.runs);
>     std::vector<brick::Open> open;
>     fg::brep::score(s.placed, m.body, m.poses, kTolerance, here, open, 8);
>     fg::brep::settle(s.stands, m.body, m.poses, kTolerance, here, open, 8);
>     // One solid at a time, the least of them is the answer.
>     std::vector<brick::Score> least(m.runs);
>     std::vector<std::uint32_t> most(m.runs, 0);
>     for (std::size_t k = 0; k < s.placed.size(); ++k) {
>       std::vector<brick::Score> alone(m.runs);
>       open.clear();
>       fg::brep::score(std::span(&s.placed[k], 1), m.body, m.poses, kTolerance, alone, open, 8);
>       fg::brep::settle(std::span(&s.stands[k], 1), m.body, m.poses, kTolerance, alone, open, 8);
>       for (std::size_t r = 0; r < m.runs; ++r) {
>         merge(least[r], alone[r]);
>         most[r] = std::max(most[r], alone[r].gouging);
>       }
>     }
>     std::size_t gouged = 0;
>     for (std::size_t r = 0; r < m.runs; ++r) {
>       const std::string where = std::string(group.name) + " run " + std::to_string(r);
>       EXPECT_NEAR(here[r].clearance, least[r].clearance, 2.2e-3) << where;
>       EXPECT_GE(here[r].gouging + here[r].unsure, most[r]) << where;
>       EXPECT_LE(here[r].gouging, least[r].gouging + least[r].unsure) << where;
>       EXPECT_LT(here[r].solid, s.stands.size()) << where;
>       gouged += here[r].gouging != 0 ? 1 : 0;
>     }
>     std::cout << "[ measured ] " << group.name << ": " << m.runs << " runs, " << gouged
>               << " cut into something\n";
>
>     std::string why;
>     std::vector<std::shared_ptr<fg::gpu::BrickEngine>> solids;
>     for (const auto& b : s.bricks) {
>       solids.push_back(fg::gpu::BrickEngine::create(*b, why));
>       if (solids.back() == nullptr) {
>         GTEST_SKIP() << "no graphics card: " << why;
>       }
>     }
>     const auto card = fg::gpu::BrickEngine::join(solids, s.places, why);
>     ASSERT_NE(card, nullptr) << why;
>     fg::gpu::BrickEngine* const engines[] = {card.get()};
>     std::vector<brick::Score> there(m.runs);
>     fg::gpu::ScoreReport report;
>     ASSERT_TRUE(
>         fg::gpu::score(engines, s.stands, m.body, m.poses, kTolerance, there, 8, report, why))
>         << why;
>     EXPECT_EQ(std::memcmp(here.data(), there.data(), here.size() * sizeof(brick::Score)), 0)
>         << group.name;
>   }
> }
>
> // The scores against the reference asked about every ball of every pose.
> TEST(Bricks, ScoresAreThoseOfTheReference) {
>   std::size_t poses = 0;
>   std::size_t open_in_all = 0;
>   std::size_t asked = 0;
>   std::size_t wide = 0;
>   std::size_t runs_in_all = 0;
>   double worst = 0.0;
>   for (const char* file : kModels) {
>     const auto b = bricks_of(file, fg::brep::motion_options());
>     ASSERT_NE(b, nullptr) << file;
>     const Motion m = motion_of(*b, kSeed + 2, full_tier() ? 400 : 40, 25);
>     ASSERT_EQ(fg::brep::check_poses(m.body, m.poses, m.runs), "");
>     std::vector<brick::Score> runs(m.runs);
>     std::vector<brick::Open> open;
>     score(*b, m.body, m.poses, kTolerance, runs, open, 4);
>     asked += settle(*b->set, m.body, m.poses, kTolerance, runs, open, 4);
>     open_in_all += open.size();
>     poses += m.poses.size();
>     runs_in_all += runs.size();
>     for (std::size_t r = 0; r < m.runs; ++r) {
>       double lo = 1e30;  // the true least clearance is in lo..hi
>       double hi = 1e30;
>       std::uint32_t gouging = 0;  // certainly
>       std::uint32_t may = 0;      // perhaps
>       for (const brick::Pose& p : m.poses) {
>         if (p.run != r) {
>           continue;
>         }
>         double pose_lo = 1e30;
>         double pose_hi = 1e30;
>         for (const brick::Ball& ball : m.body) {
>           const double w = p.turn[0];
>           const Vec3 v{p.turn[1], p.turn[2], p.turn[3]};
>           const Vec3 at{ball.x, ball.y, ball.z};
>           const Vec3 moved =
>               Vec3{p.x, p.y, p.z} +
>               (1.0 / (w * w + dot(v, v))) *
>                   ((w * w - dot(v, v)) * at + (2.0 * dot(v, at)) * v + (2.0 * w) * cross(v, at));
>           const FaceSetSample s = b->set->eval(moved);
>           if (s.lower_ok && s.upper_ok) {
>             pose_lo = std::min(pose_lo, s.value.lo() - ball.radius);
>             pose_hi = std::min(pose_hi, s.value.hi() - ball.radius);
>           } else {
>             // Somewhere within the nearest thing it knows, on either side.
>             const double far = std::max(std::fabs(s.value.lo()), std::fabs(s.value.hi()));
>             pose_lo = std::min(pose_lo, -far - ball.radius);
>             pose_hi = std::min(pose_hi, far - ball.radius);
>           }
>         }
>         lo = std::min(lo, pose_lo);
>         hi = std::min(hi, pose_hi);
>         gouging += pose_hi < -kTolerance - 1.1e-3 ? 1 : 0;
>         may += pose_lo < -kTolerance + 1.1e-3 ? 1 : 0;
>       }
>       const brick::Score& s = runs[r];
>       const std::string where = std::string(file) + " run " + std::to_string(r);
>       const double gap = b->slack + 1e-9;
>       EXPECT_LE(s.at_least, hi + gap) << where;
>       if (s.clearance < brick::kFar) {
>         EXPECT_GE(s.clearance + s.bound, lo - gap) << where;
>         EXPECT_LE(s.bound, 1.1e-3) << where;
>         EXPECT_LE(s.at_least, s.clearance) << where;
>         if (s.at_least > s.clearance - 1.1e-3) {
>           worst = std::max(worst, s.clearance - hi);
>           EXPECT_LE(s.clearance - s.bound, hi + gap + 1.1e-3) << where;
>         } else {
>           ++wide;
>         }
>         EXPECT_NEAR(std::hypot(s.gx, s.gy, s.gz), 1.0, 1e-4) << where;
>       }
>       EXPECT_LE(s.gouging, may) << where;
>       EXPECT_GE(s.gouging + s.unsure, gouging) << where;
>     }
>   }
>   std::cout << "[ measured ] " << runs_in_all << " runs, " << poses
>             << " poses of 12 balls: " << open_in_all << " poses left open, " << asked
>             << " asked of the reference, " << wide
>             << " runs with a wide answer, largest difference " << worst << " mm\n";
> }
>
> // The card gives the scores of the processor, bit for bit, also when two engines share the work.
> TEST(Bricks, OneCardOrTwoGiveTheSameScores) {
>   std::size_t poses = 0;
>   for (const char* file : kModels) {
>     const auto b = bricks_of(file, fg::brep::motion_options());
>     ASSERT_NE(b, nullptr) << file;
>     const bool big = std::string(file) == "bracket.stp";  // more than one share of the work
>     const Motion m = motion_of(*b, kSeed + 3, 100, big ? 6000 : 50);
>     std::string why;
>     const auto one = fg::gpu::BrickEngine::create(*b, why);
>     if (one == nullptr) {
>       GTEST_SKIP() << "no graphics card: " << why;
>     }
>     const auto two = fg::gpu::BrickEngine::create(*b, why);
>     ASSERT_NE(two, nullptr) << why;
>     std::vector<brick::Score> here(m.runs);
>     std::vector<brick::Open> open;
>     score(*b, m.body, m.poses, kTolerance, here, open, 8);
>     settle(*b->set, m.body, m.poses, kTolerance, here, open, 8);
>     fg::gpu::BrickEngine* const both[] = {one.get(), two.get()};
>     const fg::brep::Stand alone{b->set.get(), {}};
>     for (const std::size_t count : {std::size_t{1}, std::size_t{2}}) {
>       std::vector<brick::Score> there(m.runs);
>       fg::gpu::ScoreReport report;
>       ASSERT_TRUE(fg::gpu::score(std::span(both, count), std::span(&alone, 1), m.body, m.poses,
>                                  kTolerance, there, 8, report, why))
>           << file << ": " << why;
>       EXPECT_EQ(report.open, open.size()) << file;
>       std::size_t different = 0;
>       for (std::size_t r = 0; r < m.runs; ++r) {
>         different += std::memcmp(&here[r], &there[r], sizeof(brick::Score)) != 0 ? 1 : 0;
>       }
>       EXPECT_EQ(different, 0U) << file << " with " << count;
>     }
>     poses += m.poses.size();
>   }
>   std::cout << "[ measured ] one engine and two give the scores of the processor: " << poses
>             << " poses of 12 balls\n";
> }
>
> // Every third pose is left out and put on the open list instead. The reference then has to bring
> // the same scores.
> TEST(Bricks, OpenPosesAreSettledByTheReference) {
>   std::size_t asked = 0;
>   for (const char* file : {"bracket.stp", "cylinder_cut.stp", "torus_piece.stp"}) {
>     const auto b = bricks_of(file, fg::brep::motion_options());
>     ASSERT_NE(b, nullptr) << file;
>     const Motion m = motion_of(*b, kSeed + 4, 60, 25);
>     std::vector<brick::Score> all(m.runs);
>     std::vector<brick::Open> open;
>     score(*b, m.body, m.poses, kTolerance, all, open, 4);
>     std::vector<brick::Score> some(m.runs);
>     open.clear();
>     const brick::Placed alone = brick::placed(b->view());
>     for (std::uint32_t i = 0; i < m.poses.size(); ++i) {
>       if (i % 3 == 0) {
>         open.push_back({i, -brick::kFar, 0, i % 2 == 0 ? 1U : 0U});
>         some[m.poses[i].run].unsure += i % 2 == 0 ? 1 : 0;
>       } else {
>         merge(some[m.poses[i].run], add_pose(full_score(&alone, 1, nullptr, m.body.data(),
>                                                         static_cast<std::uint32_t>(m.body.size()),
>                                                         brick::reach_of(m.body), m.poses[i]),
>                                              i, kTolerance, false));
>       }
>     }
>     asked += settle(*b->set, m.body, m.poses, kTolerance, some, open, 4);
>     for (std::size_t r = 0; r < m.runs; ++r) {
>       const std::string where = std::string(file) + " run " + std::to_string(r);
>       // The bricks know no more than a range when a part of the tool is outside their cube.
>       EXPECT_GE(some[r].clearance, all[r].at_least - 1e-3) << where;
>       EXPECT_LE(some[r].clearance, all[r].clearance + 1e-3) << where;
>       EXPECT_NEAR(all[r].gouging, some[r].gouging, 1) << where;  // one may be right at the limit
>       EXPECT_LE(some[r].at_least, some[r].clearance) << where;
>       EXPECT_GE(some[r].gouging + 100U, some[r].unsure) << where;  // a count never falls below zero
>     }
>   }
>   EXPECT_EQ(asked, 1500U);
> }
>
> TEST(Bricks, PosesThatMeanNothingAreRefused) {
>   const std::vector<brick::Ball> body{{0.0F, 0.0F, 0.0F, 1.0F}};
>   std::vector<brick::Pose> poses{{0.0, 0.0, 0.0, {1.0F, 0.0F, 0.0F, 0.0F}, 0, 0}};
>   EXPECT_EQ(fg::brep::check_poses(body, poses, 1), "");
>   EXPECT_NE(fg::brep::check_poses({}, poses, 1), "");
>   EXPECT_NE(fg::brep::check_poses(body, poses, 0), "");
>   poses[0].design = 2;
>   EXPECT_EQ(fg::brep::check_poses(body, poses, 1), "");
>   EXPECT_EQ(fg::brep::check_poses(body, poses, 1, 3), "");
>   EXPECT_NE(fg::brep::check_poses(body, poses, 1, 2), "");
>   poses[0].turn[0] = 0.0F;
>   EXPECT_NE(fg::brep::check_poses(body, poses, 1), "");
>   poses[0].turn[0] = 1.0F;
>   poses[0].y = std::nan("");
>   EXPECT_NE(fg::brep::check_poses(body, poses, 1), "");
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Group_2]] - `contains` [EXTRACTED]
- [[Memory_4]] - `imports` [EXTRACTED]
- [[Motion]] - `contains` [EXTRACTED]
- [[Standing]] - `contains` [EXTRACTED]
- [[TEST()_44]] - `contains` [EXTRACTED]
- [[Tally_4]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[brick_score.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[bricks_of()_1]] - `contains` [EXTRACTED]
- [[check_7]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[compare()_2]] - `contains` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[frame()]] - `contains` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[groups()]] - `contains` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[iterator]] - `imports` [EXTRACTED]
- [[motion_of()]] - `contains` [EXTRACTED]
- [[points_of()_2]] - `contains` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[report()_2]] - `contains` [EXTRACTED]
- [[sha256.h]] - `imports` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[stand()]] - `contains` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[tool()]] - `contains` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225