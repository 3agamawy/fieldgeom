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

File [tests/bricks_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp) · 455 lines

Recent commits:

- 2026-12-07 · `c74b6f08` · gpu: scores of simulated motions, worked out on one or several cards
- 2026-12-07 · `91951d36` · bricks: built level by level in small steps, on the processor or on the graphics card
- 2026-12-07 · `e0c3e662` · bricks: one solid as float32 cells with a stated error, on the processor and on the graphics card

Opening comment:

```cpp
// Tests for the bricks of an imported solid (docs/specs/STEP4.md). The float32 answers are held
// against the float64 reference, which the tests of face_set_test.cpp hold against formulas,
// brute force and rays.
```

> [!abstract]- Full source (455 lines)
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
> #include "fieldgeom/brep/brick_score.h"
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
>     // Where a face that is not evaluated is just as near, the reference says nothing. The distance
>     // is known all the same, as long as that face is not nearer by more than the bound.
>     if ((!s.lower_ok || !s.upper_ok) &&
>         !(b.set->unevaluated(points[i]) >= std::fabs(a.value) - a.bound)) {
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
>     for (const std::size_t count : {std::size_t{1}, std::size_t{2}}) {
>       std::vector<brick::Score> there(m.runs);
>       fg::gpu::ScoreReport report;
>       ASSERT_TRUE(fg::gpu::score(std::span(both, count), *b->set, m.body, m.poses, kTolerance,
>                                  there, 8, report, why))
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
>     const brick::View view = b->view();
>     for (std::uint32_t i = 0; i < m.poses.size(); ++i) {
>       if (i % 3 == 0) {
>         open.push_back({i, -brick::kFar, 0, i % 2 == 0 ? 1U : 0U});
>         some[m.poses[i].run].unsure += i % 2 == 0 ? 1 : 0;
>       } else {
>         merge(some[m.poses[i].run],
>               add_pose(score_pose(view, m.body.data(), static_cast<std::uint32_t>(m.body.size()),
>                                   m.poses[i]),
>                        i, kTolerance, false));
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
- [[Motion]] - `contains` [EXTRACTED]
- [[TEST()_10]] - `contains` [EXTRACTED]
- [[Tally_2]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[brick_score.h]] - `imports` [EXTRACTED]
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
- [[motion_of()]] - `contains` [EXTRACTED]
- [[points_of()]] - `contains` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[report()]] - `contains` [EXTRACTED]
- [[string_76]] - `imports` [EXTRACTED]
- [[thread_2]] - `imports` [EXTRACTED]
- [[tool()]] - `contains` [EXTRACTED]
- [[vector_81]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40