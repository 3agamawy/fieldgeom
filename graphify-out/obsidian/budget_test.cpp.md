---
source_file: "tests/budget_test.cpp"
type: "code"
community: "Community 184"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# budget_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/budget_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/budget_test.cpp) · 212 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time

Opening comment:

```cpp
// Step #33: limits of memory and of time, tiles, the way back to the reference, and faults
// (docs/specs/PHASE_2_M1.md, marks 164 to 167).
```

> [!abstract]- Full source (212 lines)
> ```cpp
> // Step #33: limits of memory and of time, tiles, the way back to the reference, and faults
> // (docs/specs/PHASE_2_M1.md, marks 164 to 167).
> #include <gtest/gtest.h>
>
> #include <cstdio>
> #include <cstring>
> #include <memory>
> #include <stdexcept>
> #include <vector>
>
> #include "cut_support.h"
> #include "fieldgeom/eval/budget.h"
> #include "fieldgeom/eval/evaluator.h"
>
> namespace {
>
> using namespace fg;
> using fg::test::Numbers;
>
> // An evaluator that answers as the reference does, and can be made to fail: at its call number
> // `throw_at` it throws, and at call number `wrong_at` it gives answers that are 1 mm off.
> class Planted final : public eval::Evaluator {
>  public:
>   explicit Planted(std::shared_ptr<const compile::Program> program)
>       : inner_(eval::make_reference_evaluator(std::move(program))) {}
>   void eval(std::span<const Vec3> points, const eval::EvalOptions& options,
>             std::span<eval::Sample> out) const override {
>     const int call = calls++;
>     largest = std::max(largest, points.size());
>     if (call == throw_at) throw std::runtime_error("the card was lost");
>     inner_->eval(points, options, out);
>     if (call == wrong_at) {
>       for (eval::Sample& s : out) s.value += 1.0;
>     }
>   }
>   void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override {
>     inner_->range(boxes, out);
>   }
>   mutable int calls = 0;
>   mutable std::size_t largest = 0;
>   int throw_at = -1;
>   int wrong_at = -1;
>
>  private:
>   std::unique_ptr<eval::Evaluator> inner_;
> };
>
> bool same_bits(const eval::Sample& a, const eval::Sample& b) {
>   return std::memcmp(&a.value, &b.value, 8) == 0 &&
>          std::memcmp(&a.error_bound, &b.error_bound, 8) == 0 &&
>          std::memcmp(&a.gradient, &b.gradient, sizeof(Vec3)) == 0 && a.patch == b.patch &&
>          a.status == b.status;
> }
>
> // A heavy sweep: a cube of 100 mm under 2,000 moves of a ball end, and points all over it.
> struct Heavy {
>   std::shared_ptr<const compile::Program> program;
>   std::vector<Vec3> points;
>   std::vector<eval::Sample> whole;  // the answers of one run without limits
> };
> const Heavy& heavy() {
>   static const Heavy h = [] {
>     Heavy out;
>     graph::Graph g;
>     const graph::NodeId root = test::cube(g, 100.0);
>     process::Stock stock(g, root);
>     std::vector<sweep::Move> moves;
>     for (int j = 0; j < 2000; ++j) {
>       const double y = 0.05 * j;
>       const double z = 97.0 + 0.5 * ((j % 7) / 7.0);
>       moves.push_back(j % 2 == 0 ? sweep::Move{{-5, y, z}, {105, y, z}}
>                                  : sweep::Move{{105, y, z}, {-5, y, z}});
>     }
>     stock.cut(sweep::ball_end(3.0, 30.0), moves);
>     out.program = stock.program().program;
>     Numbers rng(0x5eed0164);
>     for (int i = 0; i < 600; ++i) out.points.push_back(rng.in({0, 0, 90}, {100, 100, 101}));
>     out.whole.resize(out.points.size());
>     eval::make_reference_evaluator(out.program)->eval(out.points, {}, out.whole);
>     return out;
>   }();
>   return h;
> }
>
> int differing(const std::vector<eval::Sample>& a, const std::vector<eval::Sample>& b) {
>   int n = 0;
>   for (std::size_t i = 0; i < a.size(); ++i) n += same_bits(a[i], b[i]) ? 0 : 1;
>   return n;
> }
>
> // Mark 164: under a small limit of memory the batch is answered in tiles, and the tiles give the
> // bits of the run that was not tiled.
> TEST(Budget, TilesGiveTheBitsOfTheWholeRun) {
>   const Heavy& h = heavy();
>   ASSERT_NE(h.program, nullptr);
>   const auto reference = eval::make_reference_evaluator(h.program);
>   Planted fast(h.program);
>   const eval::Cost cost{4096, 64};
>   eval::Limits limits;
>   limits.memory = 4096 + 64 * 50;  // room for 50 points
>   const eval::Budgeted got = eval::evaluate_within(&fast, cost, *reference, h.points, {}, limits);
>   EXPECT_EQ(differing(got.samples, h.whole), 0);
>   EXPECT_EQ(got.tile_points, 50u);
>   EXPECT_EQ(got.tiles, 12u);
>   EXPECT_EQ(fast.largest, 50u);
>   EXPECT_EQ(got.fast, 600u);
>   EXPECT_EQ(got.reference + got.not_done, 0u);
>   EXPECT_LE(got.peak, limits.memory);
>   EXPECT_EQ(got.needed, 4096u + 64u * 600u);
>   EXPECT_TRUE(got.why_reference.empty());
>   EXPECT_GT(got.seconds, 0.0);
>   std::printf(
>       "budget: 600 points of a sweep of 2,000 moves in %llu tiles of %llu points, "
>       "%llu of %llu bytes at most, %.2f s, 0 answers differ from the whole run\n",
>       static_cast<unsigned long long>(got.tiles), static_cast<unsigned long long>(got.tile_points),
>       static_cast<unsigned long long>(got.peak), static_cast<unsigned long long>(limits.memory),
>       got.seconds);
>   // Too little memory for one point: the reference answers all of it, and says why.
>   limits.memory = 1000;
>   const eval::Budgeted none = eval::evaluate_within(&fast, cost, *reference, h.points, {}, limits);
>   EXPECT_EQ(differing(none.samples, h.whole), 0);
>   EXPECT_EQ(none.reference, 600u);
>   EXPECT_EQ(none.tile_points, 0u);
>   EXPECT_NE(none.why_reference.find("not enough memory"), std::string::npos);
>   const eval::Budgeted bare = eval::evaluate_within(nullptr, cost, *reference, h.points, {}, {});
>   EXPECT_EQ(bare.reference, 600u);
>   EXPECT_NE(bare.why_reference.find("no fast evaluator"), std::string::npos);
> }
>
> // Mark 165: a batch that runs out of time, or is cancelled, stops with what it has. Every point
> // has its answer or the reason it has none, and a point without an answer is unknown.
> TEST(Budget, OutOfTimeEveryPointHasAnAnswerOrAReason) {
>   const Heavy& h = heavy();
>   const auto reference = eval::make_reference_evaluator(h.program);
>   for (const bool with_fast : {true, false}) {
>     Planted fast(h.program);
>     double seconds = 0.0;
>     const eval::Clock clock = [&] { return seconds += 1.0; };  // every look takes a second
>     eval::Limits limits;
>     limits.memory = 4096 + 64 * 50;
>     limits.seconds = 6.5;
>     limits.reference_tile = 50;
>     const eval::Budgeted got = eval::evaluate_within(with_fast ? &fast : nullptr, {4096, 64},
>                                                      *reference, h.points, {}, limits, {}, clock);
>     EXPECT_GT(got.fast + got.reference, 0u);
>     EXPECT_GT(got.not_done, 0u);
>     EXPECT_EQ(got.fast + got.reference + got.not_done, 600u);
>     for (std::size_t i = 0; i < h.points.size(); ++i) {
>       if (got.origin[i] == eval::Origin::NotDone) {
>         ASSERT_EQ(got.missing[i], eval::Missing::OutOfTime);
>         ASSERT_EQ(got.samples[i].status, eval::Status::Unknown);
>         ASSERT_EQ(got.samples[i].value, 0.0);
>       } else {
>         ASSERT_EQ(got.missing[i], eval::Missing::Nothing);
>         ASSERT_TRUE(same_bits(got.samples[i], h.whole[i])) << i;
>       }
>     }
>     std::printf("budget: out of time (%s): %llu points answered, %llu not done and marked so\n",
>                 with_fast ? "fast" : "reference",
>                 static_cast<unsigned long long>(got.fast + got.reference),
>                 static_cast<unsigned long long>(got.not_done));
>   }
>   int looks = 0;
>   eval::Limits few;
>   few.reference_tile = 100;
>   const eval::Budgeted stopped = eval::evaluate_within(nullptr, {}, *reference, h.points, {}, few,
>                                                        [&] { return ++looks > 3; });
>   EXPECT_GT(stopped.not_done, 0u);
>   EXPECT_EQ(stopped.missing.back(), eval::Missing::Cancelled);
> }
>
> // Mark 166: a fault that is planted is reported, and no wrong answer leaves.
> TEST(Budget, APlantedFaultIsReportedAndNoWrongAnswerLeaves) {
>   const Heavy& h = heavy();
>   const auto reference = eval::make_reference_evaluator(h.program);
>   eval::Limits limits;
>   limits.memory = 4096 + 64 * 50;
>   limits.recheck = 4;
>   for (int at = 0; at < 12; at += 5) {
>     // The fast evaluator throws in the middle of the batch.
>     Planted lost(h.program);
>     lost.throw_at = at;  // a tile is one call of it: the checks go to the reference
>     const eval::Budgeted a =
>         eval::evaluate_within(&lost, {4096, 64}, *reference, h.points, {}, limits);
>     EXPECT_EQ(differing(a.samples, h.whole), 0) << at;
>     ASSERT_EQ(a.faults.size(), 1u);
>     EXPECT_NE(a.faults[0].find("the card was lost"), std::string::npos) << a.faults[0];
>     EXPECT_EQ(a.fast, 50u * static_cast<unsigned>(at));
>     EXPECT_EQ(a.reference, 600u - 50u * static_cast<unsigned>(at));
>     EXPECT_EQ(lost.calls, at + 1);  // it was not asked again
>     EXPECT_NE(a.why_reference.find("fault"), std::string::npos);
>     // The fast evaluator answers wrongly and says nothing.
>     Planted wrong(h.program);
>     wrong.wrong_at = at;
>     const eval::Budgeted b =
>         eval::evaluate_within(&wrong, {4096, 64}, *reference, h.points, {}, limits);
>     EXPECT_EQ(differing(b.samples, h.whole), 0) << at;
>     ASSERT_EQ(b.faults.size(), 1u);
>     EXPECT_NE(b.faults[0].find("the reference"), std::string::npos) << b.faults[0];
>     EXPECT_EQ(b.fast, 50u * static_cast<unsigned>(at));
>   }
>   // Without the check, a silent fault is not seen. That is why the check is there.
>   Planted wrong(h.program);
>   wrong.wrong_at = 3;
>   limits.recheck = 0;
>   const eval::Budgeted blind =
>       eval::evaluate_within(&wrong, {4096, 64}, *reference, h.points, {}, limits);
>   EXPECT_EQ(differing(blind.samples, h.whole), 50);
>   EXPECT_TRUE(blind.faults.empty());
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Heavy]] - `contains` [EXTRACTED]
- [[Memory_4]] - `imports` [EXTRACTED]
- [[Planted]] - `contains` [EXTRACTED]
- [[TEST()_24]] - `contains` [EXTRACTED]
- [[budget.h]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[cut_support.h]] - `imports` [EXTRACTED]
- [[differing()]] - `contains` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[heavy()]] - `contains` [EXTRACTED]
- [[same_bits()_3]] - `contains` [EXTRACTED]
- [[stdexcept]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184