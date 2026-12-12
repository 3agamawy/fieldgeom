---
source_file: "tests/frames_test.cpp"
type: "code"
community: "Community 367"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_367
---

# frames_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/frames_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/frames_test.cpp) · 232 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time

Opening comment:

```cpp
// Step #32: the frames of several bodies, from machine zero down to the tool
// (docs/specs/PHASE_2_M1.md, marks 159 to 163).
```

> [!abstract]- Full source (232 lines)
> ```cpp
> // Step #32: the frames of several bodies, from machine zero down to the tool
> // (docs/specs/PHASE_2_M1.md, marks 159 to 163).
> #include <gtest/gtest.h>
>
> #include <cmath>
> #include <cstdio>
> #include <string>
> #include <vector>
>
> #include "cut_support.h"
> #include "fieldgeom/process/frames.h"
> #include "fieldgeom/process/stock.h"
>
> namespace {
>
> using namespace fg;
> using fg::process::FrameId;
> using fg::process::Frames;
> using fg::process::Placed;
> using fg::test::Numbers;
>
> Frame3 about_z(const Vec3& origin, double degrees) {
>   const double a = degrees * 3.14159265358979323846 / 180.0;
>   return {origin, {std::cos(a), std::sin(a), 0.0}, {-std::sin(a), std::cos(a), 0.0}, {0, 0, 1}};
> }
> Frame3 about_x(const Vec3& origin, double degrees) {
>   const double a = degrees * 3.14159265358979323846 / 180.0;
>   return {origin, {1, 0, 0}, {0.0, std::cos(a), std::sin(a)}, {0.0, -std::sin(a), std::cos(a)}};
> }
>
> // One setup: a fixture on the table, the stock on the fixture, and the frame the moves are
> // programmed in, tilted against the stock (a 3+2 setup). `away` moves the fixture away from
> // machine zero and turns it.
> struct Rig {
>   process::Stock stock;
>   FrameId stock_frame;
>   FrameId work;
> };
> Rig rig(const Vec3& away, double turn, double tilt) {
>   Frames frames;
>   const FrameId fixture = frames.add("fixture", Frames::machine(), about_z(away, turn));
>   const FrameId stock_frame = frames.add("stock", fixture, about_z({120.0, 40.0, 15.0}, turn / 3));
>   const FrameId work = frames.add("work", stock_frame, about_x({20.0, 20.0, 40.0}, tilt));
>   graph::Graph g;
>   const graph::NodeId root = test::cube(g, 40.0);
>   Rig s{process::Stock(frames, stock_frame, g, root), stock_frame, work};
>   // Programmed in the work frame: its origin is the middle of the top of the cube.
>   s.stock.cut(
>       sweep::ball_end(3.0, 40.0),
>       {{{-30, -6, -2}, {30, -6, -2}}, {{30, -6, -2}, {30, 4, -3}}, {{30, 4, -3}, {-30, 4, -3}}},
>       work);
>   return s;
> }
>
> std::vector<Placed> points_in(FrameId frame, int n) {
>   Numbers rng(0x5eed0159);
>   std::vector<Placed> out;
>   for (int i = 0; i < n; ++i) {
>     out.push_back({frame, rng.in({-5, -5, 20}, {45, 45, 48})});
>   }
>   return out;
> }
>
> // Marks 159 and 160: the same stock, tool and moves away from machine zero and in a turned and
> // tilted setup give the answers of the setup at machine zero, within the bounds they state, and
> // the bound grows with the distance by no more than 64 steps of a float64 at that distance.
> TEST(Frames, FarAndTiltedSetupsGiveTheSameAnswers) {
>   const Rig home = rig({0, 0, 0}, 0.0, 20.0);
>   const std::vector<Placed> ask = points_in(home.stock_frame, 1500);
>   const auto base = home.stock.probe(ask);
>   ASSERT_EQ(base.size(), ask.size());
>   double base_bound = 0.0;
>   for (const auto& s : base) base_bound = std::max(base_bound, s.sample.error_bound);
>   std::printf("frames: at machine zero the widest bound is %.3e mm\n", base_bound);
>   for (const double away : {1e3, 1e4, 1e5, 1e6}) {
>     const Rig placed = rig({away, -0.75 * away, 0.4 * away}, 30.0, 20.0);
>     const auto got = placed.stock.probe(ask);
>     ASSERT_EQ(got.size(), ask.size());
>     double widest = 0.0;
>     double apart = 0.0;
>     int status_differs = 0;
>     for (std::size_t i = 0; i < ask.size(); ++i) {
>       const eval::Sample& a = base[i].sample;
>       const eval::Sample& b = got[i].sample;
>       ASSERT_NE(b.status, eval::Status::Unknown);
>       status_differs += a.status != b.status;
>       if (a.status == eval::Status::Certified && b.status == eval::Status::Certified) {
>         ASSERT_LE(std::fabs(a.value - b.value), a.error_bound + b.error_bound) << away << " " << i;
>         apart = std::max(apart, std::fabs(a.value - b.value));
>       } else {
>         // A lower bound on both sides: neither may say more than the other allows.
>         ASSERT_LE(std::fabs(a.value - b.value), a.error_bound + b.error_bound + 1e-6) << i;
>       }
>       widest = std::max(widest, b.error_bound);
>     }
>     const double step = std::nextafter(away, 2 * away) - away;
>     EXPECT_LE(widest, 1e-8 + 64.0 * step) << away;
>     std::printf(
>         "frames: %.0e mm from machine zero, turned 30 and tilted 20 degrees: answers "
>         "%.3e mm apart at most, widest bound %.3e mm (%.1f steps of a float64 there), "
>         "%d statuses differ\n",
>         away, apart, widest, widest / step, status_differs);
>   }
> }
>
> // Mark 162: with the away points rounded to float32 first, the check fails. So it can fail.
> TEST(Frames, RoundedToFloat32TheCheckFails) {
>   const Rig home = rig({0, 0, 0}, 0.0, 20.0);
>   const Rig placed = rig({2000.0, -1500.0, 800.0}, 30.0, 20.0);
>   const std::vector<Placed> ask = points_in(home.stock_frame, 600);
>   const auto base = home.stock.probe(ask);
>   std::vector<Placed> rounded;
>   for (const Placed& p : ask) {
>     IVec3 box;
>     ASSERT_TRUE(placed.stock.frames().move(p, Frames::machine(), box));
>     const Vec3 m = box.mid();
>     rounded.push_back({Frames::machine(),
>                        {static_cast<double>(static_cast<float>(m.x)),
>                         static_cast<double>(static_cast<float>(m.y)),
>                         static_cast<double>(static_cast<float>(m.z))}});
>   }
>   const auto got = placed.stock.probe(rounded);
>   ASSERT_EQ(got.size(), ask.size());
>   int fails = 0;
>   int both = 0;
>   double worst = 0.0;
>   for (std::size_t i = 0; i < ask.size(); ++i) {
>     const eval::Sample& a = base[i].sample;
>     const eval::Sample& b = got[i].sample;
>     if (a.status != eval::Status::Certified || b.status != eval::Status::Certified) continue;
>     ++both;
>     fails += std::fabs(a.value - b.value) > a.error_bound + b.error_bound;
>     worst = std::max(worst, std::fabs(a.value - b.value));
>   }
>   EXPECT_GT(fails * 2, both);
>   std::printf(
>       "frames: points rounded to float32 at 2,600 mm: %d of %d answers leave their "
>       "bounds, by up to %.3e mm\n",
>       fails, both, worst);
> }
>
> // Mark 161: a point of one frame asked of a field of another is refused, and both are named.
> TEST(Frames, MixedFramesAreRefusedByName) {
>   const Rig s = rig({500.0, 200.0, 100.0}, 30.0, 20.0);
>   const process::FramedField field = s.stock.field(s.stock.state());
>   ASSERT_NE(field.program, nullptr);
>   const std::vector<Placed> ask = {{Frames::machine(), {600, 300, 150}}, {s.work, {0, 0, 5}}};
>   std::vector<eval::Sample> out(2);
>   const auto refused = process::probe(s.stock.frames(), field, ask, out);
>   ASSERT_TRUE(refused.has_value());
>   EXPECT_EQ(refused->code, "frames.mixed");
>   EXPECT_NE(refused->message.find("\"work\""), std::string::npos) << refused->message;
>   EXPECT_NE(refused->message.find("\"machine\""), std::string::npos) << refused->message;
>   EXPECT_EQ(out[0].status, eval::Status::Unknown);  // nothing was answered
>   // Asked to move it, the engine does, and says what the move added.
>   std::vector<double> moved(2);
>   ASSERT_FALSE(process::probe(s.stock.frames(), field, ask, out, process::Mixing::Move, moved));
>   EXPECT_EQ(moved[0], 0.0);
>   EXPECT_GT(moved[1], 0.0);
>   EXPECT_LT(moved[1], 1e-11);
>   EXPECT_NE(out[1].status, eval::Status::Unknown);
>   // A frame that does not exist is no frame, whatever is asked.
>   const std::vector<Placed> lost = {{FrameId{99}, {0, 0, 0}}};
>   const auto unknown = process::probe(s.stock.frames(), field, lost,
>                                       std::span<eval::Sample>(out).first(1), process::Mixing::Move);
>   ASSERT_TRUE(unknown.has_value());
>   EXPECT_EQ(unknown->code, "frames.unknown");
> }
>
> // Mark 163: several placements of one stock give the same answers, each in its own frame.
> TEST(Frames, SeveralPlacementsOfOneStockAgree) {
>   const Rig a = rig({300.0, 100.0, 50.0}, 10.0, 15.0);
>   const Rig b = rig({-900.0, 1400.0, 250.0}, 115.0, 15.0);
>   const std::vector<Placed> ask = points_in(a.stock_frame, 800);
>   const auto in_a = a.stock.probe(ask);
>   const auto in_b = b.stock.probe(ask);
>   ASSERT_EQ(in_a.size(), ask.size());
>   ASSERT_EQ(in_b.size(), ask.size());
>   double apart = 0.0;
>   for (std::size_t i = 0; i < ask.size(); ++i) {
>     const eval::Sample& x = in_a[i].sample;
>     const eval::Sample& y = in_b[i].sample;
>     if (x.status == eval::Status::Certified && y.status == eval::Status::Certified) {
>       ASSERT_LE(std::fabs(x.value - y.value), x.error_bound + y.error_bound) << i;
>       apart = std::max(apart, std::fabs(x.value - y.value));
>     }
>   }
>   std::printf("frames: two placements of one stock, answers %.3e mm apart at most\n", apart);
> }
>
> // A transform there and back lands on the point, within the box it states.
> TEST(Frames, ThereAndBackIsThePoint) {
>   Frames frames;
>   std::string why;
>   const FrameId a = frames.add("a", Frames::machine(), about_z({1234.5, -987.25, 333.0}, 37.0));
>   const FrameId b = frames.add("b", a, about_x({-40.0, 12.5, 7.0}, -52.0));
>   const FrameId c = frames.add("c", Frames::machine(), about_x({55.0, 66.0, -77.0}, 123.0));
>   ASSERT_NE(b.v, 0u);
>   ASSERT_NE(c.v, 0u);
>   EXPECT_EQ(frames.add("b", a, Frame3{}, &why).v, 0u);
>   EXPECT_NE(why.find("already"), std::string::npos) << why;
>   Frame3 skew;
>   skew.x = {1.0, 0.1, 0.0};
>   EXPECT_EQ(frames.add("skew", a, skew, &why).v, 0u);
>   EXPECT_NE(why.find("perpendicular"), std::string::npos) << why;
>   EXPECT_EQ(frames.add("orphan", FrameId{42}, Frame3{}, &why).v, 0u);
>   EXPECT_EQ(frames.find("b"), b);
>   EXPECT_EQ(frames.parent(b), a);
>   EXPECT_EQ(frames.chain(b).size(), 2u);
>   Numbers rng(0x5eed0163);
>   double widest = 0.0;
>   for (int i = 0; i < 2000; ++i) {
>     const Vec3 p = rng.in({-200, -200, -200}, {200, 200, 200});
>     IVec3 there;
>     ASSERT_TRUE(frames.move({b, p}, c, there));
>     process::Link back;
>     ASSERT_TRUE(frames.between(c, b, back));
>     const IVec3 again = back.map.apply(there);
>     ASSERT_TRUE(again.contains(p)) << i;
>     widest = std::max(widest, rad(again));
>     EXPECT_LE(back.stretch.lo(), 1.0);
>     EXPECT_GE(back.stretch.hi(), 1.0);
>     EXPECT_LE(back.stretch.hi() - back.stretch.lo(), 1e-12);
>   }
>   EXPECT_LE(widest, 1e-10);
>   std::printf(
>       "frames: there and back through four frames, the point is in a box of radius "
>       "%.3e mm at most\n",
>       widest);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Rig]] - `contains` [EXTRACTED]
- [[TEST()_25]] - `contains` [EXTRACTED]
- [[about_x()]] - `contains` [EXTRACTED]
- [[about_z()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cut_support.h]] - `imports` [EXTRACTED]
- [[frames.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[points_in()]] - `contains` [EXTRACTED]
- [[rig()]] - `contains` [EXTRACTED]
- [[stock.h]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_367