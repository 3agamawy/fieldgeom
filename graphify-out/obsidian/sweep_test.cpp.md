---
source_file: "tests/sweep_test.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# sweep_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/sweep_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/sweep_test.cpp) · 274 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time

Opening comment:

```cpp
// C1: the cusp between two passes of a ball end, and the tests that belong to sweeps
// (docs/specs/C1.md; docs/specs/PHASE_2_M1.md, marks 146 to 152).
```

> [!abstract]- Full source (274 lines)
> ```cpp
> // C1: the cusp between two passes of a ball end, and the tests that belong to sweeps
> // (docs/specs/C1.md; docs/specs/PHASE_2_M1.md, marks 146 to 152).
> #include <gtest/gtest.h>
>
> #include <cmath>
> #include <cstdio>
> #include <cstring>
> #include <string>
> #include <vector>
>
> #include "cut_support.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/query/query.h"
> #include "fieldgeom/sweep/sweep.h"
>
> namespace {
>
> using namespace fg;
> using fg::test::Numbers;
>
> // The height the brief gives for R = 2 mm and a step of 0.1 mm: R - sqrt(R^2 - (s/2)^2).
> constexpr double kCusp = 0.000625097686779504;
>
> std::uint64_t bits(double x) {
>   std::uint64_t b = 0;
>   std::memcpy(&b, &x, 8);
>   return b;
> }
>
> // Mark 146: the closed form lies in the enclosure, and the enclosure is no wider than 2 nm.
> TEST(Cusp, TheHeightIsTheClosedFormWithinANanometre) {
>   const process::Stock stock = test::cusp_stock();
>   const auto compiled = stock.program();
>   ASSERT_NE(compiled.program, nullptr);
>   const Box3 window{{5.0, 9.0, 18.5}, {15.0, 11.0, 20.5}};
>   const query::Highest h = query::highest_point(*compiled.program, window, 1e-9);
>   ASSERT_TRUE(h.found);
>   EXPECT_TRUE(h.complete);
>   const double lo = h.z.lo() - 19.0;
>   const double hi = h.z.hi() - 19.0;
>   EXPECT_LE(lo, kCusp);
>   EXPECT_GE(hi, kCusp);
>   EXPECT_LE(h.z.rad(), 1e-6);  // the mark: a half-width of 1 nm
>   std::printf(
>       "cusp: height in [%.15f, %.15f] mm above the tip, closed form %.15f, half-width "
>       "%.3e mm, %llu boxes, halved %llu times along x, %llu along y, %llu along z\n",
>       lo, hi, kCusp, h.z.rad(), static_cast<unsigned long long>(h.boxes),
>       static_cast<unsigned long long>(h.cuts[0]), static_cast<unsigned long long>(h.cuts[1]),
>       static_cast<unsigned long long>(h.cuts[2]));
>   // Mark 151: the same bits from every compiler. These are the two ends of the enclosure as MSVC
>   // and clang-cl both gave them on 2026-12-11 (docs/reports/PHASE_2_M1.md).
>   std::printf("cusp bits: %016llx %016llx\n", static_cast<unsigned long long>(bits(h.z.lo())),
>               static_cast<unsigned long long>(bits(h.z.hi())));
>   EXPECT_EQ(bits(h.z.lo()), 0x40330028f7640000ULL);
>   EXPECT_EQ(bits(h.z.hi()), 0x40330028f7680000ULL);
>   EXPECT_EQ(h.boxes, 3532u);
> }
>
> // Mark 147: the highest points are midway between two moves, in every gap of the window.
> TEST(Cusp, TheHighestPointsAreMidwayBetweenTheMoves) {
>   const process::Stock stock = test::cusp_stock();
>   const auto compiled = stock.program();
>   ASSERT_NE(compiled.program, nullptr);
>   const std::vector<sweep::Move> moves = test::cusp_moves();
>   double least = 1.0;
>   double most = 0.0;
>   for (int j = 10; j < 30; ++j) {
>     const double y0 = moves[static_cast<std::size_t>(j)].from.y;
>     const double y1 = moves[static_cast<std::size_t>(j) + 1].from.y;
>     const Box3 gap{{5.0, y0, 18.5}, {15.0, y1, 20.5}};
>     const query::Highest h = query::highest_point(*compiled.program, gap, 1e-9);
>     ASSERT_TRUE(h.found && h.complete) << j;
>     EXPECT_LE(h.z.lo() - 19.0, kCusp + 1e-12) << j;
>     EXPECT_GE(h.z.hi() - 19.0, kCusp - 1e-12) << j;
>     EXPECT_NEAR(h.at.y, 0.5 * (y0 + y1), 1e-4) << j;  // where the height was found
>     least = std::min(least, h.z.lo() - 19.0);
>     most = std::max(most, h.z.hi() - 19.0);
>     // The point midway at the closed-form height is on the surface.
>     const eval::Detail on =
>         eval::evaluate(*compiled.program, {10.0, 0.5 * (y0 + y1), 19.0 + kCusp});
>     EXPECT_LE(std::fabs(on.field.mid()), 1e-9) << j;
>   }
>   std::printf("cusp: 20 gaps, heights from %.15f to %.15f mm\n", least, most);
> }
>
> // Mark 148: the record of a cut face names the nearest move, and the cutting stage of the tool.
> TEST(Cusp, TheRecordNamesTheNearestMove) {
>   const process::Stock stock = test::cusp_stock();
>   const auto compiled = stock.program();
>   ASSERT_NE(compiled.program, nullptr);
>   const std::vector<sweep::Move> moves = test::cusp_moves();
>   Numbers rng(0x5eed0148);
>   int checked = 0;
>   for (int i = 0; i < 400; ++i) {
>     const int j = 10 + static_cast<int>(rng.next() % 20);
>     // A little off the middle of a groove, so that one move is nearest, just under the surface.
>     const double y = moves[static_cast<std::size_t>(j)].from.y + rng.between(-0.04, 0.04);
>     const Vec3 p{rng.between(5.0, 15.0), y, 19.0 - rng.between(0.001, 0.2)};
>     const eval::Sample s = eval::evaluate(*compiled.program, p).sample;
>     ASSERT_EQ(s.status, eval::Status::Certified);
>     ASSERT_LT(s.value, 0.0);
>     EXPECT_EQ(s.patch.role(), SurfaceRole::SweptCut);
>     EXPECT_EQ(s.patch.op_id(), static_cast<std::uint64_t>(j));
>     EXPECT_EQ(stock.move_of(s.patch, stock.state()), static_cast<std::uint64_t>(j) + 1);
>     EXPECT_EQ(stock.zone_of(s.patch, stock.state()), SurfaceRole::CuttingFlute);
>     ++checked;
>   }
>   EXPECT_EQ(checked, 400);
> }
>
> // Mark 149: what a ball sweeps along a straight move is a capsule. Below the centres of the ball
> // the tool is its ball, so there the swept field is the distance to the capsule about the path
> // of the centre.
> TEST(Sweep, ABallSweepsACapsule) {
>   Numbers rng(0x5eed0149);
>   double worst_gap = 0.0;
>   double worst_width = 0.0;
>   int outside = 0;
>   for (int i = 0; i < 4000; ++i) {
>     const double radius = rng.between(0.5, 6.0);
>     sweep::Move mv;
>     mv.from = rng.in({-20, -20, -20}, {20, 20, 20});
>     mv.to = i % 4 == 0 ? Vec3{rng.between(-20, 20), rng.between(-20, 20), mv.from.z}
>                        : rng.in({-20, -20, -20}, {20, 20, 20});
>     const auto swept = sweep::Swept::make(sweep::ball_end(radius, 60.0), {mv});
>     ASSERT_NE(swept, nullptr);
>     Vec3 p = rng.in({-30, -30, -40}, {30, 30, 20});
>     p.z = std::min(p.z, std::min(mv.from.z, mv.to.z) + radius);  // below the centres
>     const Vec3 a = mv.from + Vec3{0, 0, radius};
>     const Vec3 b = mv.to + Vec3{0, 0, radius};
>     const Vec3 ab = b - a;
>     const double t = dot(ab, ab) > 0 ? std::clamp(dot(p - a, ab) / dot(ab, ab), 0.0, 1.0) : 0.0;
>     const double capsule = norm(p - (a + t * ab)) - radius;
>     const sweep::SweptSample s = swept->eval(p);
>     EXPECT_TRUE(s.upper_ok);
>     EXPECT_LE(s.value.lo(), capsule + 1e-10) << i;
>     if (capsule > 1e-6) {
>       ++outside;
>       ASSERT_TRUE(s.lower_ok) << i << ": [" << s.value.lo() << ", " << s.value.hi() << "] against "
>                               << capsule;
>       EXPECT_GE(s.value.hi(), capsule - 1e-10) << i;
>       worst_gap = std::max(worst_gap, std::fabs(s.value.mid() - capsule));
>       worst_width = std::max(worst_width, s.value.hi() - s.value.lo());
>     } else if (capsule < -1e-6) {
>       // Inside, the least distance is how deep the point is in the ball at one place: the
>       // capsule's own depth, which for a capsule is the same.
>       EXPECT_NEAR(s.value.hi(), capsule, 1e-8) << i;
>     }
>   }
>   EXPECT_GT(outside, 2000);
>   EXPECT_LE(worst_gap, 1e-9);
>   EXPECT_LE(worst_width, 1e-9);
>   std::printf(
>       "ball against capsule: %d points outside, value off by at most %.3e mm, widest "
>       "enclosure %.3e mm\n",
>       outside, worst_gap, worst_width);
> }
>
> // Mark 150: the swept field against the least of the tool's distance over many places along the
> // move, for a ball end, a flat end and a bull nose, on level, upright and slanted moves.
> TEST(Sweep, TheLeastOverAMoveMatchesManyPlacesAlongIt) {
>   Numbers rng(0x5eed0150);
>   double worst_gap = 0.0;
>   double worst_width = 0.0;
>   int outside = 0;
>   for (int i = 0; i < 1500; ++i) {
>     const double radius = rng.between(1.0, 6.0);
>     const double corner = i % 3 == 0 ? radius : (i % 3 == 1 ? 0.0 : rng.between(0.1, 0.9) * radius);
>     const double length = radius + rng.between(2.0, 20.0);
>     sweep::Move mv;
>     mv.from = rng.in({-10, -10, -10}, {10, 10, 10});
>     const int kind = i % 5;
>     mv.to = kind == 0   ? Vec3{rng.between(-10, 10), rng.between(-10, 10), mv.from.z}
>             : kind == 1 ? Vec3{mv.from.x, mv.from.y, rng.between(-10, 10)}
>                         : rng.in({-10, -10, -10}, {10, 10, 10});
>     const auto swept = sweep::Swept::make(sweep::bull_nose(radius, corner, length), {mv});
>     ASSERT_NE(swept, nullptr);
>     const Vec3 p = rng.in({-20, -20, -20}, {20, 20, 35});
>     const double plain = test::plain_swept(radius, corner, length, mv, p);
>     const sweep::SweptSample s = swept->eval(p);
>     // The search of the reference ends within about 1e-9 of the least.
>     EXPECT_LE(s.value.lo(), plain + 1e-8) << i;
>     if (plain > 1e-6) {
>       ++outside;
>       ASSERT_TRUE(s.lower_ok) << i;
>       EXPECT_GE(s.value.hi(), plain - 1e-8) << i;
>       worst_gap = std::max(worst_gap, std::fabs(s.value.mid() - plain));
>       worst_width = std::max(worst_width, s.value.hi() - s.value.lo());
>     }
>   }
>   EXPECT_GT(outside, 700);
>   EXPECT_LE(worst_width, 1e-9);
>   std::printf(
>       "sweep against places along the move: %d points outside, value off by at most "
>       "%.3e mm, widest enclosure %.3e mm\n",
>       outside, worst_gap, worst_width);
> }
>
> // The distance to one stage against the outline taken piece by piece.
> TEST(Sweep, AStageIsItsOutline) {
>   Numbers rng(0x5eed0151);
>   double worst = 0.0;
>   for (int i = 0; i < 20000; ++i) {
>     const double radius = rng.between(0.5, 8.0);
>     const double corner =
>         i % 3 == 0 ? radius : (i % 3 == 1 ? 0.0 : rng.between(0.05, 0.95) * radius);
>     const double length = corner + rng.between(0.5, 20.0);
>     const sweep::Profile tool = sweep::bull_nose(radius, corner, length);
>     const double r = rng.between(0.0, 12.0);
>     const double z = rng.between(-6.0, 30.0);
>     const Interval d = sweep::stage_distance(tool.stages[0], Interval(r), Interval(z));
>     const double plain = test::plain_tool(radius, corner, length, r, z);
>     EXPECT_LE(d.lo(), plain + 1e-12) << i;
>     EXPECT_GE(d.hi(), plain - 1e-12) << i;
>     worst = std::max(worst, d.hi() - d.lo());
>   }
>   EXPECT_LE(worst, 1e-12);
>   std::printf("stage against its outline: 20000 points, widest enclosure %.3e mm\n", worst);
> }
>
> // The range over a box contains the field at every point of the box.
> TEST(Sweep, RangesContainTheFieldOverABox) {
>   Numbers rng(0x5eed0152);
>   int checked = 0;
>   for (int i = 0; i < 300; ++i) {
>     std::vector<sweep::Move> moves;
>     Vec3 at = rng.in({-10, -10, 0}, {10, 10, 10});
>     for (int k = 0; k < 6; ++k) {
>       const Vec3 to = k % 2 == 0 ? Vec3{rng.between(-10, 10), rng.between(-10, 10), at.z}
>                                  : rng.in({-10, -10, 0}, {10, 10, 10});
>       moves.push_back({at, to});
>       at = to;
>     }
>     const auto swept = sweep::Swept::make(sweep::bull_nose(3.0, 1.0, 12.0), moves);
>     ASSERT_NE(swept, nullptr);
>     const Vec3 c = rng.in({-14, -14, -4}, {14, 14, 16});
>     const Vec3 h = rng.in({0.01, 0.01, 0.01}, {3, 3, 3});
>     const Box3 box{c - h, c + h};
>     const sweep::SweptRange r = swept->range(IVec3(box));
>     for (int k = 0; k < 20; ++k) {
>       const sweep::SweptSample s = swept->eval_all(rng.in(box.lo, box.hi));
>       // What the range holds is the least distance itself, before a point of the surface near
>       // the answer widens it downward.
>       EXPECT_LE(r.value.lo(), s.value.hi() + 1e-12);
>       EXPECT_GE(r.value.hi(), s.value.hi() - 1e-9);
>       ++checked;
>     }
>   }
>   EXPECT_EQ(checked, 6000);
> }
>
> // A tool that cannot be used is refused in words.
> TEST(Sweep, AToolThatCannotBeUsedIsRefused) {
>   std::string why;
>   EXPECT_EQ(sweep::Swept::make(sweep::Profile{}, {{{0, 0, 0}, {1, 0, 0}}}, &why), nullptr);
>   EXPECT_NE(why.find("no stage"), std::string::npos) << why;
>   EXPECT_EQ(sweep::Swept::make(sweep::bull_nose(2.0, 3.0, 10.0), {{{0, 0, 0}, {1, 0, 0}}}, &why),
>             nullptr);
>   EXPECT_NE(why.find("corner"), std::string::npos) << why;
>   EXPECT_EQ(sweep::Swept::make(sweep::ball_end(2.0, 1.0), {{{0, 0, 0}, {1, 0, 0}}}, &why), nullptr);
>   EXPECT_NE(why.find("top"), std::string::npos) << why;
>   EXPECT_EQ(sweep::Swept::make(sweep::ball_end(2.0, 10.0), {}, &why), nullptr);
>   EXPECT_NE(why.find("no move"), std::string::npos) << why;
>   // A measured tool: its numbers are ranges, and its distance holds every tool they allow.
>   sweep::Profile measured = sweep::ball_end(2.0, 10.0);
>   measured.stages[0].radius = Interval(1.99, 2.01);
>   measured.stages[0].corner = Interval(1.99, 1.99);
>   const Interval d = sweep::stage_distance(measured.stages[0], Interval(5.0), Interval(4.0));
>   EXPECT_LE(d.lo(), 5.0 - 2.01);
>   EXPECT_GE(d.hi(), 5.0 - 1.99);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[TEST()_31]] - `contains` [EXTRACTED]
- [[bits()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[cut_support.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[sweep.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185