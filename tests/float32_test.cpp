// C2 in float32: the kernel of the GPU, on the processor and on the GPU
// (docs/specs/C2.md, marks 172 to 174).
#include <gtest/gtest.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>

#include "cut_support.h"
#include "fieldgeom/compile/program.h"
#include "fieldgeom/eval/budget.h"
#include "fieldgeom/eval/evaluator.h"
#include "fieldgeom/gpu/sweep_engine.h"
#include "fieldgeom/process/float32.h"
#include "fieldgeom/process/stock.h"
#include "fieldgeom/query/query.h"
#include "fieldgeom/sweep/packed.h"
#include "fieldgeom/sweep/sweep.h"

namespace {

using namespace fg;
using fg::test::Dome;
using fg::test::Numbers;
using fg::test::Scene;
using sweep::f32::Answer;
using sweep::f32::Query;

// The height the brief gives for R = 2 mm and a step of 0.1 mm: R - sqrt(R^2 - (s/2)^2).
constexpr double kCusp = 0.000625097686779504;

// Two ranges that both contain one number have a number in common.
bool meet(const Answer& a, const Interval& b) {
  return static_cast<double>(a.lo) <= b.hi() && b.lo() <= static_cast<double>(a.hi);
}
bool same(const Answer& a, const Answer& b) { return std::memcmp(&a, &b, sizeof(Answer)) == 0; }
bool same(const eval::Sample& a, const eval::Sample& b) {
  return std::memcmp(&a.value, &b.value, 8) == 0 &&
         std::memcmp(&a.error_bound, &b.error_bound, 8) == 0 && a.status == b.status;
}
double half_width(const Answer& a) { return 0.5 * a.hi - 0.5 * a.lo; }
double middle(const Answer& a) { return 0.5 * a.hi + 0.5 * a.lo; }

// A point near the path of the tool, or anywhere around it.
Vec3 a_point(Numbers& rng, const Scene& s, int i) {
  if (i % 4 == 0) {
    return rng.in({-10, -10, 40}, {110, 110, 130});
  }
  const sweep::Move& mv = s.moves[rng.next() % s.moves.size()];
  const double t = rng.between(0.0, 1.0);
  const Vec3 on = mv.from + t * (mv.to - mv.from);
  return on + Vec3{rng.between(-8, 8), rng.between(-8, 8), rng.between(-4, 30)};
}

// The GPU, or the reason there is none.
std::unique_ptr<gpu::SweepEngine> card(const sweep::Packed& packed, std::string& why,
                                       std::size_t limit = gpu::kNoLimit) {
  return gpu::SweepEngine::create(packed, why, 0, limit);
}
#define FG_NEEDS_GPU(engine, why)                   \
  if ((engine) == nullptr && gpu::devices() == 0) { \
    GTEST_SKIP() << (why);                          \
  }                                                 \
  ASSERT_NE((engine), nullptr) << (why)

// The stock of the small workload, and the same thing for the float32 kernel.
struct SmallStock {
  Dome d = test::small_dome();
  std::shared_ptr<const sweep::Swept> swept;
  std::shared_ptr<const compile::Program> program;
  std::shared_ptr<const sweep::Packed> packed;  // the block less the swept solid
  std::shared_ptr<const sweep::Packed> alone;   // the swept solid
  std::vector<Vec3> points;
};
SmallStock small_stock(int count) {
  SmallStock s;
  s.swept = sweep::Swept::make(test::dome_tool(s.d), test::dome_moves(s.d));
  graph::Graph g;
  process::Stock stock(g, test::dome_block(g, s.d));
  stock.cut(test::dome_tool(s.d), test::dome_moves(s.d));
  s.program = stock.program().program;
  const Vec3 centre{0.5 * s.d.block, 0.5 * s.d.block, s.d.apex};
  const Box3 block{{0.0, 0.0, 0.0}, {s.d.block, s.d.block, s.d.top}};
  if (s.swept != nullptr) {
    s.packed = sweep::Packed::make(*s.swept, centre, &block);
    s.alone = sweep::Packed::make(*s.swept, centre);
  }
  Numbers rng(0x5eed0172);
  for (int i = 0; i < count; ++i) {
    const double x = rng.between(-2, s.d.block + 2);
    const double y = rng.between(-2, s.d.block + 2);
    const double z =
        i % 5 == 0 ? rng.between(-5, 70) : test::dome_height(s.d, x, y) + rng.between(-2.0, 2.0);
    s.points.push_back({x, y, z});
  }
  return s;
}

// The kernel on the processor: every range holds what the reference says, for the swept solid
// and for the stock that was cut, at points and over boxes. And the walk of the index gives the
// bits of the run that asks every entry.
TEST(Float32, EveryRangeHoldsTheReference) {
  Numbers rng(0x5eed0f32);
  constexpr int kScenes = 30;
  constexpr int kPoints = 120;
  constexpr int kBoxes = 40;
  int apart = 0;
  int differ = 0;
  int points = 0;
  int boxes = 0;
  double widest = 0.0;
  double widest_near = 0.0;
  for (int n = 0; n < kScenes; ++n) {
    const Scene s = test::random_scene(rng);
    const auto swept = sweep::Swept::make(s.tool, s.moves);
    ASSERT_NE(swept, nullptr);
    graph::Graph g;
    process::Stock stock(g, test::cube(g, 100.0));
    ASSERT_TRUE(stock.cut(s.tool, s.moves));
    const auto program = stock.program().program;
    ASSERT_NE(program, nullptr);
    const Vec3 centre{50.0, 50.0, 80.0};
    const Box3 block{{0.0, 0.0, 0.0}, {100.0, 100.0, 100.0}};
    std::string why;
    const auto alone = sweep::Packed::make(*swept, centre, nullptr, &why);
    const auto cut = sweep::Packed::make(*swept, centre, &block, &why);
    ASSERT_NE(alone, nullptr) << why;
    ASSERT_NE(cut, nullptr) << why;

    std::vector<Vec3> at;
    std::vector<Query> queries;
    for (int i = 0; i < kPoints; ++i) {
      at.push_back(a_point(rng, s, i));
      queries.push_back(sweep::query_of(at.back()));
    }
    std::vector<Box3> box;
    for (int i = 0; i < kBoxes; ++i) {
      const Vec3 c = a_point(rng, s, i);
      const Vec3 half{rng.between(0.0, 1.0), rng.between(0.0, 1.0), rng.between(0.0, 1.0)};
      box.push_back({c - half, c + half});
      queries.push_back(sweep::query_of(box.back()));
    }
    std::vector<Answer> walked(queries.size());
    std::vector<Answer> all(queries.size());
    std::vector<Answer> stocked(queries.size());
    alone->answer(queries, walked);
    alone->answer(queries, all, true);
    cut->answer(queries, stocked);
    for (std::size_t i = 0; i < queries.size(); ++i) {
      differ += same(walked[i], all[i]) ? 0 : 1;
    }
    for (int i = 0; i < kPoints; ++i) {
      const Interval ref = swept->field(IVec3(at[i])).value;
      apart += meet(walked[i], ref) ? 0 : 1;
      apart += meet(stocked[i], eval::evaluate(*program, at[i]).field) ? 0 : 1;
      widest = std::max(widest, half_width(walked[i]));
      if (std::fabs(ref.mid()) < 5.0) widest_near = std::max(widest_near, half_width(walked[i]));
      ++points;
    }
    for (int i = 0; i < kBoxes; ++i) {
      const Answer& a = walked[kPoints + i];
      // Over a box the true range of the field is in both ranges, and so is the field at any
      // point of the box.
      apart += meet(a, swept->field(IVec3(box[i])).value) ? 0 : 1;
      apart += meet(a, swept->field(IVec3(IVec3(box[i]).mid())).value) ? 0 : 1;
      apart += meet(stocked[kPoints + i], eval::field_range(*program, IVec3(box[i]))) ? 0 : 1;
      ++boxes;
    }
  }
  EXPECT_EQ(apart, 0);
  EXPECT_EQ(differ, 0);
  std::printf(
      "float32 on the processor: %d scenes, %d points and %d boxes, each for the swept solid "
      "and for the stock that was cut; ranges that do not hold the reference %d; answers that "
      "differ between the walk and every entry asked %d; widest half-width at a point %.3e mm, "
      "within 5 mm of the tool %.3e mm\n",
      kScenes, points, boxes, apart, differ, widest, widest_near);
}

// The stock of the cusp case of C1 for the float32 kernel, counted from the middle of the window.
std::shared_ptr<const sweep::Packed> cusp_packed() {
  const auto swept = sweep::Swept::make(sweep::ball_end(2.0, 10.0), test::cusp_moves());
  const Box3 block{{0.0, 0.0, 0.0}, {20.0, 20.0, 20.0}};
  return swept == nullptr ? nullptr : sweep::Packed::make(*swept, {10.0, 10.0, 19.5}, &block);
}
const Box3 kCuspWindow{{5.0, 9.0, 18.5}, {15.0, 11.0, 20.5}};
// How narrow the height is asked for, in mm. The GPU rounds each end correctly and gets to
// 2 nm. The processor rounds one step farther out, and a search for 2 nm does not end there:
// its ranges cannot tell the last few nanometres apart. It is asked for 20 nm.
constexpr double kCuspWidth = 2e-5;
constexpr double kCuspWidthOnTheGpu = 2e-6;

void expect_the_cusp(const query::Highest& h, const char* where, double seconds) {
  ASSERT_TRUE(h.found);
  EXPECT_TRUE(h.complete);
  const double lo = h.z.lo() - 19.0;
  const double hi = h.z.hi() - 19.0;
  EXPECT_LE(lo, kCusp);
  EXPECT_GE(hi, kCusp);
  EXPECT_LE(h.z.rad(), 5e-5);  // mark 173: a half-width of 50 nm
  std::printf(
      "cusp in float32 %s: height in [%.9f, %.9f] mm above the tip, closed form %.9f, "
      "half-width %.3e mm, %llu boxes, %.2f s\n",
      where, lo, hi, kCusp, h.z.rad(), static_cast<unsigned long long>(h.boxes), seconds);
}

double seconds_since(std::chrono::steady_clock::time_point start) {
  return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
}

// Mark 173 on the processor: the kernel that the GPU runs.
TEST(Float32, TheCuspIsTheClosedFormWithin50Nanometres) {
  const auto packed = cusp_packed();
  ASSERT_NE(packed, nullptr);
  const auto start = std::chrono::steady_clock::now();
  const query::Highest h = query::highest_point(
      [&](const IVec3& box) {
        const Query q = sweep::query_of(box.box());
        Answer a{};
        packed->answer({&q, 1}, {&a, 1});
        return sweep::range_of(a);
      },
      kCuspWindow, kCuspWidth);
  expect_the_cusp(h, "on the processor", seconds_since(start));
}

// Mark 172: at seeded points every answer of the GPU lies within its stated bound of the
// reference, and the GPU certifies nothing that the reference does not.
TEST(GpuSweep, EveryAnswerIsWithinItsBoundOfTheReference) {
  const SmallStock s = small_stock(4000);
  ASSERT_NE(s.alone, nullptr);
  ASSERT_NE(s.packed, nullptr);
  ASSERT_NE(s.program, nullptr);
  std::string why;
  const auto alone = card(*s.alone, why);
  FG_NEEDS_GPU(alone, why);
  const auto cut = card(*s.packed, why);
  ASSERT_NE(cut, nullptr) << why;

  std::vector<Query> queries;
  for (const Vec3& p : s.points) queries.push_back(sweep::query_of(p));
  std::vector<Answer> said(queries.size());
  ASSERT_TRUE(alone->answer(queries, said, why)) << why;
  const double on_card = alone->seconds();

  // The swept solid: the plain field of the reference, and what it certifies.
  int outside = 0;
  int stronger = 0;
  int certified = 0;
  int other_move = 0;
  double widest = 0.0;
  double widest_near = 0.0;
  double farthest = 0.0;
  for (std::size_t i = 0; i < s.points.size(); ++i) {
    const sweep::SweptField ref = s.swept->field(IVec3(s.points[i]));
    const double apart = std::fabs(middle(said[i]) - ref.value.mid());
    outside += apart <= half_width(said[i]) + ref.value.rad() ? 0 : 1;
    farthest = std::max(farthest, apart);
    widest = std::max(widest, half_width(said[i]));
    if (std::fabs(ref.value.mid()) < 5.0) {
      widest_near = std::max(widest_near, half_width(said[i]));
    }
    other_move += said[i].move == ref.move && said[i].stage == ref.stage ? 0 : 1;
    if (said[i].lo > 0.0F) {
      ++certified;
      const sweep::SweptSample full = s.swept->eval(s.points[i]);
      stronger += full.lower_ok && full.upper_ok ? 0 : 1;
    }
  }
  EXPECT_EQ(outside, 0);
  EXPECT_EQ(stronger, 0);

  // The stock that was cut, as samples: against the samples of the reference.
  const auto fast =
      process::make_float32_evaluator([&](std::span<const Query> q, std::span<Answer> out,
                                          std::string& w) { return cut->answer(q, out, w); },
                                      true);
  const auto reference = eval::make_reference_evaluator(s.program);
  std::vector<eval::Sample> got(s.points.size());
  std::vector<eval::Sample> want(s.points.size());
  fast->eval(s.points, {}, got);
  reference->eval(s.points, {}, want);
  int stock_outside = 0;
  int stock_stronger = 0;
  int stock_certified = 0;
  int reference_certified = 0;
  double stock_widest = 0.0;
  for (std::size_t i = 0; i < s.points.size(); ++i) {
    const bool sure = got[i].status == eval::Status::Certified;
    stock_certified += sure ? 1 : 0;
    reference_certified += want[i].status == eval::Status::Certified ? 1 : 0;
    stock_stronger += sure && want[i].status != eval::Status::Certified ? 1 : 0;
    if (got[i].status == want[i].status) {
      const double apart = std::fabs(got[i].value - want[i].value);
      stock_outside += apart <= got[i].error_bound + want[i].error_bound ? 0 : 1;
    }
    if (sure) stock_widest = std::max(stock_widest, got[i].error_bound);
  }
  EXPECT_EQ(stock_outside, 0);
  EXPECT_EQ(stock_stronger, 0);
  std::printf(
      "GPU against the reference, %s: %zu moves, %zu points. Swept solid: outside its stated "
      "bound %d, largest difference %.3e mm, widest stated bound %.3e mm (within 5 mm of the "
      "tool %.3e mm), certified on the GPU %d, of them not certified by the reference %d, "
      "another move or stage named %d; %.3f s on the GPU, %.1f us a point. Stock: outside "
      "%d, certified on the GPU %d (reference %d), of them not certified by the reference %d, "
      "widest certified bound %.3e mm\n",
      "small workload", s.swept->moves().size(), s.points.size(), outside, farthest, widest,
      widest_near, certified, stronger, other_move, on_card,
      on_card / static_cast<double>(s.points.size()) * 1e6, stock_outside, stock_certified,
      reference_certified, stock_stronger, stock_widest);
}

// Mark 173 on the GPU.
TEST(GpuSweep, TheCuspIsTheClosedFormWithin50Nanometres) {
  const auto packed = cusp_packed();
  ASSERT_NE(packed, nullptr);
  std::string why;
  const auto engine = card(*packed, why);
  FG_NEEDS_GPU(engine, why);
  const auto start = std::chrono::steady_clock::now();
  const query::Highest h = query::highest_point(
      [&](const IVec3& box) {
        const Query q = sweep::query_of(box.box());
        Answer a{};
        std::string failed;
        if (!engine->answer({&q, 1}, {&a, 1}, failed)) throw std::runtime_error(failed);
        return sweep::range_of(a);
      },
      kCuspWindow, kCuspWidthOnTheGpu);
  expect_the_cusp(h, "on the GPU", seconds_since(start));
}

// Mark 174: under a forced small limit of memory the work is tiled and gives the bits of the run
// that was not tiled. A planted fault is reported, and no wrong answer leaves.
TEST(GpuSweep, TilesGiveTheBitsOfTheWholeRunAndAFaultIsCaught) {
  const SmallStock s = small_stock(3000);
  ASSERT_NE(s.packed, nullptr);
  ASSERT_NE(s.program, nullptr);
  std::string why;
  const auto whole_engine = card(*s.packed, why);
  FG_NEEDS_GPU(whole_engine, why);
  const auto reference = eval::make_reference_evaluator(s.program, 4);
  const eval::Cost cost{whole_engine->bytes(), gpu::SweepEngine::kBytesAQuery};
  const auto on = [](gpu::SweepEngine& e) {
    return process::make_float32_evaluator([&e](std::span<const Query> q, std::span<Answer> out,
                                                std::string& w) { return e.answer(q, out, w); },
                                           true);
  };

  // Without a limit: one tile. And what the reference says, for what goes back to it.
  const auto fast = on(*whole_engine);
  eval::Limits none;
  none.recheck = 8;
  const eval::Budgeted whole =
      eval::evaluate_within(fast.get(), cost, *reference, s.points, {}, none);
  EXPECT_EQ(whole.tiles, 1u);
  EXPECT_EQ(whole.fast, s.points.size());
  EXPECT_TRUE(whole.faults.empty()) << whole.faults[0];
  std::vector<eval::Sample> want(s.points.size());
  reference->eval(s.points, {}, want);

  // Room for 250 points beside the lists. The engine itself is held to the same bytes.
  constexpr std::size_t kTile = 250;
  eval::Limits limits;
  limits.memory = cost.fixed + cost.per_point * kTile;
  limits.recheck = 8;
  const auto small_engine = card(*s.packed, why, limits.memory);
  ASSERT_NE(small_engine, nullptr) << why;
  const auto tiled_fast = on(*small_engine);
  const eval::Budgeted tiled =
      eval::evaluate_within(tiled_fast.get(), cost, *reference, s.points, {}, limits);
  int differ = 0;
  for (std::size_t i = 0; i < s.points.size(); ++i) {
    differ += same(tiled.samples[i], whole.samples[i]) ? 0 : 1;
  }
  EXPECT_EQ(differ, 0);
  EXPECT_EQ(tiled.tile_points, kTile);
  EXPECT_EQ(tiled.tiles, s.points.size() / kTile);
  EXPECT_EQ(tiled.fast, s.points.size());
  EXPECT_LE(tiled.peak, limits.memory);
  EXPECT_TRUE(tiled.faults.empty());
  // One query more than the bytes allow: the engine refuses, and says that memory is short.
  {
    std::vector<Query> many(kTile + 1, sweep::query_of(s.points[0]));
    std::vector<Answer> out(many.size());
    std::string short_why;
    EXPECT_FALSE(small_engine->answer(many, out, short_why));
    EXPECT_TRUE(gpu::short_of_memory(short_why)) << short_why;
  }
  // No room for the lists: there is no engine, and the reference answers everything.
  {
    std::string short_why;
    EXPECT_EQ(card(*s.packed, short_why, cost.fixed - 1), nullptr);
    EXPECT_TRUE(gpu::short_of_memory(short_why)) << short_why;
    eval::Limits tight;
    tight.memory = cost.fixed - 1;
    const eval::Budgeted back =
        eval::evaluate_within(tiled_fast.get(), cost, *reference, s.points, {}, tight);
    EXPECT_EQ(back.reference, s.points.size());
    EXPECT_NE(back.why_reference.find("not enough memory"), std::string::npos);
  }

  // Planted faults, between the GPU and the layer of limits: at its call number `at` the GPU is
  // lost, or it gives answers that are 1 mm off and says nothing.
  int wrong_left = 0;
  int caught = 0;
  for (const bool silent : {false, true}) {
    for (const int at : {0, 5, 11}) {
      int calls = 0;
      const auto planted = process::make_float32_evaluator(
          [&](std::span<const Query> q, std::span<Answer> out, std::string& w) {
            const int call = calls++;
            if (call == at && !silent) {
              w = "the card was lost";
              return false;
            }
            if (!small_engine->answer(q, out, w)) return false;
            if (call == at) {
              for (Answer& a : out) {
                a.lo += 1.0F;
                a.hi += 1.0F;
              }
            }
            return true;
          },
          true);
      const eval::Budgeted b =
          eval::evaluate_within(planted.get(), cost, *reference, s.points, {}, limits);
      ASSERT_EQ(b.faults.size(), 1u) << (silent ? "silent " : "lost ") << at;
      caught += 1;
      EXPECT_NE(b.faults[0].find(silent ? "the reference" : "the card was lost"), std::string::npos)
          << b.faults[0];
      EXPECT_EQ(b.fast, kTile * static_cast<std::size_t>(at));
      EXPECT_EQ(b.reference, s.points.size() - kTile * static_cast<std::size_t>(at));
      EXPECT_EQ(calls, at + 1);  // it was not asked again
      for (std::size_t i = 0; i < s.points.size(); ++i) {
        const bool right = b.origin[i] == eval::Origin::Fast ? same(b.samples[i], whole.samples[i])
                                                             : b.samples[i] == want[i];
        wrong_left += right ? 0 : 1;
      }
    }
  }
  EXPECT_EQ(wrong_left, 0);
  std::printf(
      "limits on the GPU: %zu points of the small workload; the lists take %llu bytes and a "
      "query %llu; under %llu bytes %llu tiles of %llu points, at most %llu bytes, %d answers "
      "differ from the run in one tile; %d planted faults, %d reported, wrong answers that "
      "left %d\n",
      s.points.size(), static_cast<unsigned long long>(cost.fixed),
      static_cast<unsigned long long>(cost.per_point),
      static_cast<unsigned long long>(limits.memory), static_cast<unsigned long long>(tiled.tiles),
      static_cast<unsigned long long>(tiled.tile_points),
      static_cast<unsigned long long>(tiled.peak), differ, 6, caught, wrong_left);
}

}  // namespace
