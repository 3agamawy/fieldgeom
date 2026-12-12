---
source_file: "tests/stock_test.cpp"
type: "code"
community: "Community 367"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_367
---

# stock_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/stock_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/stock_test.cpp) · 304 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time

Opening comment:

```cpp
// Step #31: how the stock is held, and what an answer about it may claim
// (docs/specs/PHASE_2_M1.md, marks 153 to 158).
```

> [!abstract]- Full source (304 lines)
> ```cpp
> // Step #31: how the stock is held, and what an answer about it may claim
> // (docs/specs/PHASE_2_M1.md, marks 153 to 158).
> #include <gtest/gtest.h>
>
> #include <cmath>
> #include <cstdio>
> #include <cstring>
> #include <vector>
>
> #include "cut_support.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/process/stock.h"
>
> namespace {
>
> using namespace fg;
> using fg::test::Numbers;
>
> // A cube of 40 mm cut by a bull nose and then by a ball end: level, upright and slanted moves,
> // grooves that cross, and a plunge.
> struct Scene {
>   process::Stock stock;
>   std::vector<sweep::Move> first;
>   std::vector<sweep::Move> second;
> };
> Scene crossing_cuts() {
>   graph::Graph g;
>   const graph::NodeId root = test::cube(g, 40.0);
>   Scene s{process::Stock(g, root), {}, {}};
>   s.first = {{{-6, 12, 36}, {46, 12, 36}},
>              {{46, 12, 36}, {46, 20, 34}},
>              {{46, 20, 34}, {-6, 20, 34}},
>              {{20, 30, 50}, {20, 30, 33}}};
>   s.second = {
>       {{10, -6, 35}, {10, 46, 35}}, {{10, 46, 35}, {30, 46, 37}}, {{30, 46, 37}, {30, -6, 33}}};
>   s.stock.cut(sweep::bull_nose(4.0, 1.0, 30.0), s.first);
>   s.stock.cut(sweep::ball_end(3.0, 30.0), s.second);
>   return s;
> }
>
> // The distance from p to what the two tools swept, without the engine.
> double plain_swept(const Scene& s, const Vec3& p) {
>   double least = 1e300;
>   for (const sweep::Move& mv : s.first) {
>     least = std::min(least, test::plain_swept(4.0, 1.0, 30.0, mv, p));
>   }
>   for (const sweep::Move& mv : s.second) {
>     least = std::min(least, test::plain_swept(3.0, 3.0, 30.0, mv, p));
>   }
>   return least;
> }
> // How deep p is in the cube, above 0 inside it.
> double in_cube(const Vec3& p) {
>   return std::min({p.x, p.y, p.z, 40.0 - p.x, 40.0 - p.y, 40.0 - p.z});
> }
>
> bool same_bits(const eval::Sample& a, const eval::Sample& b) {
>   return std::memcmp(&a.value, &b.value, 8) == 0 &&
>          std::memcmp(&a.error_bound, &b.error_bound, 8) == 0 &&
>          std::memcmp(&a.gradient, &b.gradient, sizeof(Vec3)) == 0 && a.patch == b.patch &&
>          a.status == b.status;
> }
>
> // Mark 153: in the stock, the answer is the true distance: how much material is left.
> TEST(Stock, InTheMaterialTheAnswerIsTheDistance) {
>   const Scene s = crossing_cuts();
>   const auto compiled = s.stock.program();
>   ASSERT_NE(compiled.program, nullptr);
>   EXPECT_EQ(compiled.program->root_class.inside, DistanceKind::Exact);
>   EXPECT_EQ(compiled.program->root_class.outside, DistanceKind::LowerBound);
>   Numbers rng(0x5eed0153);
>   int checked = 0;
>   double worst = 0.0;
>   double widest = 0.0;
>   for (int i = 0; i < 6000 && checked < 1500; ++i) {
>     const Vec3 p = rng.in({0, 0, 20}, {40, 40, 40});
>     const double left = std::min(in_cube(p), plain_swept(s, p));
>     if (left < 1e-4) continue;  // not in the material, or on its surface
>     const eval::Sample a = eval::evaluate(*compiled.program, p).sample;
>     ASSERT_EQ(a.status, eval::Status::Certified) << i;
>     EXPECT_EQ(process::claim_of(a), process::Claim::Exact);
>     EXPECT_LE(std::fabs(a.value + left), a.error_bound + 1e-8) << i;
>     worst = std::max(worst, std::fabs(a.value + left));
>     widest = std::max(widest, a.error_bound);
>     ++checked;
>   }
>   EXPECT_EQ(checked, 1500);
>   EXPECT_LE(widest, 1e-9);
>   std::printf(
>       "stock, in the material: %d points, off the reference by at most %.3e mm, widest "
>       "bound %.3e mm\n",
>       checked, worst, widest);
> }
>
> // Marks 154 and 157: in the air an answer is a lower bound, and no point of the stock is found
> // nearer than it says. Where it is called exact, a point of the surface that near was found.
> TEST(Stock, InTheAirABoundHoldsAndExactHasAWitness) {
>   const Scene s = crossing_cuts();
>   const auto compiled = s.stock.program();
>   ASSERT_NE(compiled.program, nullptr);
>   Numbers rng(0x5eed0154);
>   int air = 0;
>   int exact = 0;
>   int bound = 0;
>   std::uint64_t tried = 0;
>   for (int i = 0; i < 4000 && air < 600; ++i) {
>     const Vec3 p = rng.in({2, 2, 30}, {38, 38, 39.5});
>     if (!(plain_swept(s, p) < -1e-3)) continue;  // not in what was cut away
>     const eval::Detail d = eval::evaluate(*compiled.program, p);
>     const eval::Sample& a = d.sample;
>     ++air;
>     ASSERT_NE(a.status, eval::Status::Unknown) << i;
>     ASSERT_GT(a.value, 0.0) << i;
>     const double at_least = a.value - a.error_bound;
>     // A search for a point of the stock that is nearer than the answer allows.
>     for (int k = 0; k < 80; ++k) {
>       Vec3 way = rng.in({-1, -1, -1}, {1, 1, 1});
>       const double len = norm(way);
>       if (len < 1e-3 || len > 1.0) continue;
>       const Vec3 c = p + (at_least * rng.between(0.0, 0.999) / len) * way;
>       ++tried;
>       const bool stock = in_cube(c) > 1e-7 && plain_swept(s, c) > 1e-7;
>       ASSERT_FALSE(stock) << "point " << i << ": material nearer than the bound says";
>     }
>     if (a.status == eval::Status::Certified) {
>       ++exact;
>       EXPECT_EQ(process::claim_of(a), process::Claim::Exact);
>       // The witness: a box that holds a point of the surface, as near as the answer says.
>       ASSERT_TRUE(d.has_closest) << i;
>       const Vec3 c = d.closest.mid();
>       EXPECT_LE(std::fabs(std::min(in_cube(c), plain_swept(s, c))), 1e-7) << i;
>       EXPECT_LE(std::fabs(norm(p - c) - a.value), a.error_bound + 1e-8) << i;
>       EXPECT_LE(a.error_bound, 1e-8) << i;
>     } else {
>       ++bound;
>       EXPECT_EQ(process::claim_of(a), process::Claim::AtLeast);
>       EXPECT_FALSE(d.has_closest);
>     }
>   }
>   EXPECT_EQ(air, 600);
>   EXPECT_GT(exact, 100);
>   EXPECT_GT(bound, 20);
>   std::printf(
>       "stock, in the air: %d points, %d exact with a witness, %d a lower bound, %llu "
>       "points tried against the bounds, none nearer\n",
>       air, exact, bound, static_cast<unsigned long long>(tried));
> }
>
> // Mark 155: above a cusp the nearest material is the ridge between two passes. The answer is a
> // lower bound there and is not called exact. Above the middle of a groove it is exact.
> TEST(Stock, ACuspIsNotCalledExact) {
>   const process::Stock stock = test::cusp_stock();
>   const std::vector<sweep::Move> moves = test::cusp_moves();
>   const double ridge = 0.5 * (moves[20].from.y + moves[21].from.y);
>   const std::vector<process::Placed> points = {
>       {process::Frames::machine(), {10.0, ridge, 19.01}},
>       {process::Frames::machine(), {10.0, moves[20].from.y, 19.005}},
>   };
>   const std::vector<process::StockSample> got = stock.probe(points);
>   ASSERT_EQ(got.size(), 2u);
>   // The ridge is 0.01 - 0.000625 mm below the first point. The tool alone says a little less.
>   const double to_ridge = 0.01 - 0.000625097686779504;
>   EXPECT_EQ(got[0].sample.status, eval::Status::BoundOnly);
>   EXPECT_EQ(got[0].claim, process::Claim::AtLeast);
>   EXPECT_GT(got[0].sample.value, 0.0);
>   EXPECT_LE(got[0].sample.value - got[0].sample.error_bound, to_ridge);
>   EXPECT_GE(got[0].sample.value, to_ridge - 1e-5);
>   EXPECT_EQ(got[0].state, 41u);
>   EXPECT_EQ(got[1].sample.status, eval::Status::Certified);
>   EXPECT_EQ(got[1].claim, process::Claim::Exact);
>   EXPECT_NEAR(got[1].sample.value, 0.005, got[1].sample.error_bound + 1e-12);
>   std::printf(
>       "above the cusp: at least %.9f mm (the ridge is %.9f mm away), %s; above the "
>       "groove: %.9f mm give or take %.3e, %s\n",
>       got[0].sample.value - got[0].sample.error_bound, to_ridge,
>       eval::to_string(got[0].sample.status), got[1].sample.value, got[1].sample.error_bound,
>       eval::to_string(got[1].sample.status));
>   // A limit is answered only where the bound proves the answer.
>   EXPECT_EQ(process::is_above(got[0].sample, 0.009), process::Answer::Yes);
>   EXPECT_EQ(process::is_above(got[0].sample, 0.0095), process::Answer::CannotSay);
>   EXPECT_EQ(process::is_below(got[0].sample, 0.5), process::Answer::CannotSay);
>   EXPECT_EQ(process::is_below(got[0].sample, 0.009), process::Answer::No);
>   EXPECT_EQ(process::is_above(got[1].sample, 0.004), process::Answer::Yes);
>   EXPECT_EQ(process::is_below(got[1].sample, 0.006), process::Answer::Yes);
>   EXPECT_EQ(process::is_above(got[1].sample, 0.006), process::Answer::No);
>   eval::Sample nothing;
>   EXPECT_EQ(process::claim_of(nothing), process::Claim::CannotSay);
>   EXPECT_EQ(process::is_above(nothing, -1e9), process::Answer::CannotSay);
> }
>
> // Mark 156: leaving out the moves whose boxes are certainly farther changes no bit of an answer.
> TEST(Stock, LeavingMovesOutChangesNoBit) {
>   // A cube of 100 mm and 60 moves that wander over it.
>   graph::Graph g;
>   const graph::NodeId root = test::cube(g, 100.0);
>   process::Stock stock(g, root);
>   Numbers rng(0x5eed0156);
>   std::vector<sweep::Move> moves;
>   Vec3 at{5, 5, 96};
>   for (int k = 0; k < 60; ++k) {
>     const Vec3 to = k % 3 == 0 ? Vec3{rng.between(0, 100), rng.between(0, 100), at.z}
>                                : Vec3{at.x + rng.between(-8, 8), at.y + rng.between(-8, 8),
>                                       rng.between(92, 99)};
>     moves.push_back({at, to});
>     at = to;
>   }
>   ASSERT_TRUE(stock.cut(sweep::bull_nose(3.0, 0.8, 25.0), moves));
>   process::Stock every = stock;
>   every.ask_every_move(true);
>   const auto fast = stock.program();
>   const auto all = every.program();
>   ASSERT_NE(fast.program, nullptr);
>   ASSERT_NE(all.program, nullptr);
>   const sweep::Swept& swept = *fast.program->sweeps[0];
>   std::uint64_t asked = 0;
>   int differ = 0;
>   for (int i = 0; i < 1000; ++i) {
>     const Vec3 p = rng.in({-5, -5, 80}, {105, 105, 105});
>     const eval::Sample a = eval::evaluate(*fast.program, p).sample;
>     const eval::Sample b = eval::evaluate(*all.program, p).sample;
>     differ += same_bits(a, b) ? 0 : 1;
>     asked += swept.asked(p);
>     const Vec3 h = rng.in({0.01, 0.01, 0.01}, {4, 4, 4});
>     const Interval ra = eval::field_range(*fast.program, IVec3(Box3{p - h, p + h}));
>     const Interval rb = eval::field_range(*all.program, IVec3(Box3{p - h, p + h}));
>     differ += ra == rb ? 0 : 1;
>   }
>   EXPECT_EQ(differ, 0);
>   EXPECT_LT(asked, 1000u * 30u);  // and moves were left out
>   std::printf(
>       "leaving moves out: 1000 points and 1000 boxes, 0 answers differ; %.1f of 60 "
>       "moves asked per point\n",
>       static_cast<double>(asked) / 1000.0);
> }
>
> // Mark 158: the stock after move i is a state of its own, the one a stock of the first i moves
> // has, and an answer names its state.
> TEST(Stock, EveryMoveIsAState) {
>   const Scene s = crossing_cuts();
>   EXPECT_EQ(s.stock.state(), 7u);
>   Numbers rng(0x5eed0158);
>   std::vector<process::Placed> points;
>   for (int i = 0; i < 300; ++i) {
>     points.push_back({process::Frames::machine(), rng.in({0, 0, 25}, {40, 40, 42})});
>   }
>   for (std::uint64_t state = 0; state <= 7; ++state) {
>     // The same moves, made one cut at a time up to this state.
>     graph::Graph g;
>     const graph::NodeId root = test::cube(g, 40.0);
>     process::Stock built(g, root);
>     const std::uint64_t one = std::min<std::uint64_t>(state, 4);
>     if (one > 0) {
>       built.cut(sweep::bull_nose(4.0, 1.0, 30.0),
>                 {s.first.begin(), s.first.begin() + static_cast<long>(one)});
>     }
>     if (state > 4) {
>       built.cut(sweep::ball_end(3.0, 30.0),
>                 {s.second.begin(), s.second.begin() + static_cast<long>(state - 4)});
>     }
>     const auto then = s.stock.probe(points, state);
>     const auto now = built.probe(points);
>     ASSERT_EQ(then.size(), points.size());
>     ASSERT_EQ(now.size(), points.size());
>     for (std::size_t i = 0; i < points.size(); ++i) {
>       EXPECT_EQ(then[i].state, state);
>       ASSERT_TRUE(same_bits(then[i].sample, now[i].sample)) << state << " " << i;
>     }
>   }
>   // State 0 is the cube, and there is no state 8.
>   const auto start = s.stock.probe({{{process::Frames::machine(), {20, 20, 39}}}}, 0);
>   ASSERT_EQ(start.size(), 1u);
>   EXPECT_NEAR(start[0].sample.value, -1.0, 1e-12);
>   const auto none = s.stock.program(8);
>   EXPECT_EQ(none.program, nullptr);
>   ASSERT_EQ(none.diagnostics.size(), 1u);
>   EXPECT_EQ(none.diagnostics[0].code, "stock.state");
>   // A record of the second cut names its move among all seven.
>   const auto cut = s.stock.probe({{{process::Frames::machine(), {10.0, 30.0, 34.9}}}});
>   ASSERT_EQ(cut.size(), 1u);
>   EXPECT_EQ(cut[0].sample.patch.role(), SurfaceRole::SweptCut);
>   EXPECT_EQ(s.stock.move_of(cut[0].sample.patch, 7), 5u);
>   EXPECT_EQ(s.stock.zone_of(cut[0].sample.patch, 7), SurfaceRole::CuttingFlute);
> }
>
> // A shank that reaches the material leaves a surface whose record says so.
> TEST(Stock, TheZoneOfTheToolIsInTheRecord) {
>   graph::Graph g;
>   const graph::NodeId root = test::cube(g, 40.0);
>   process::Stock stock(g, root);
>   // Flutes of 5 mm under a wider shank, and a pass 8 mm deep: the shank cuts the top 3 mm.
>   const sweep::Profile tool =
>       sweep::with_stage(sweep::flat_end(3.0, 5.0), 4.0, 30.0, SurfaceRole::Shank);
>   ASSERT_TRUE(stock.cut(tool, {{{-8, 20, 32}, {48, 20, 32}}}));
>   const auto got = stock.probe({{{process::Frames::machine(), {20.0, 23.2, 33.0}},
>                                  {process::Frames::machine(), {20.0, 24.2, 38.5}}}});
>   ASSERT_EQ(got.size(), 2u);
>   EXPECT_EQ(stock.zone_of(got[0].sample.patch, 1), SurfaceRole::CuttingFlute);
>   EXPECT_EQ(stock.zone_of(got[1].sample.patch, 1), SurfaceRole::Shank);
>   EXPECT_NEAR(got[0].sample.value, -0.2, 1e-9);
>   EXPECT_NEAR(got[1].sample.value, -0.2, 1e-9);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Scene_2]] - `contains` [EXTRACTED]
- [[TEST()_9]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[crossing_cuts()]] - `contains` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[cut_support.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[in_cube()]] - `contains` [EXTRACTED]
- [[plain_swept()]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[same_bits()_2]] - `contains` [EXTRACTED]
- [[stock.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_367