---
source_file: "tests/ray_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# ray_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/ray_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/ray_test.cpp) · 177 lines

Recent commits:

- 2026-12-08 · `6461e93ee` · query: ray_cast, marching by the proven lower bound

Opening comment:

```cpp
// A click in the viewer is a ray the engine follows in the field (docs/specs/P4.md, mark 44). The
// truth is a plain formula of each model, walked in tiny steps.
```

> [!abstract]- Full source (177 lines)
> ```cpp
> // A click in the viewer is a ray the engine follows in the field (docs/specs/P4.md, mark 44). The
> // truth is a plain formula of each model, walked in tiny steps.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <functional>
> #include <iostream>
> #include <random>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/query/query.h"
>
> namespace {
>
> using fg::Vec3;
> using Formula = std::function<double(const Vec3&)>;
>
> double box(const Vec3& p, const Vec3& lo, const Vec3& hi) {
>   const Vec3 c = 0.5 * (lo + hi);
>   const Vec3 q{std::abs(p.x - c.x) - 0.5 * (hi.x - lo.x), std::abs(p.y - c.y) - 0.5 * (hi.y - lo.y),
>                std::abs(p.z - c.z) - 0.5 * (hi.z - lo.z)};
>   const Vec3 out{std::max(q.x, 0.0), std::max(q.y, 0.0), std::max(q.z, 0.0)};
>   return norm(out) + std::min(std::max({q.x, q.y, q.z}), 0.0);
> }
>
> struct Known {
>   const char* file;
>   Vec3 centre;
>   double reach;  // a ball of this radius around the centre holds the part
>   Formula formula;
> };
>
> std::vector<Known> known() {
>   return {
>       {"box.stp",
>        {20, 15.25, 6.35},
>        27.0,
>        [](const Vec3& p) {
>          return box(p, {0, 0, 0}, {40, 30.5, 12.7});
>        }},
>       {"cylinder_seam.stp",
>        {5, -3, 13},
>        14.0,
>        [](const Vec3& p) {
>          const double r = std::hypot(p.x - 5.0, p.y + 3.0) - 7.5;
>          const double h = std::abs(p.z - 13.0) - 11.0;
>          return std::hypot(std::max(r, 0.0), std::max(h, 0.0)) + std::min(std::max(r, h), 0.0);
>        }},
>       {"sphere_seam.stp",
>        {1, 2, 3},
>        12.5,
>        [](const Vec3& p) {
>          return norm(p - Vec3{1, 2, 3}) - 12.5;
>        }},
>       {"torus.stp",
>        {0, 0, 5},
>        26.0,
>        [](const Vec3& p) { return std::hypot(std::hypot(p.x, p.y) - 20.0, p.z - 5.0) - 6.0; }},
>   };
> }
>
> std::shared_ptr<const fg::api::Scene> load(const std::string& file) {
>   const auto engine = fg::api::Engine::create();
>   const auto job = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/step/" + file);
>   EXPECT_EQ(job->wait(), fg::api::JobState::Succeeded);
>   return job->scene();
> }
>
> // The first place along the ray where the formula is negative, or -1.
> double walk(const Formula& f, const Vec3& o, const Vec3& d, double far, double& least) {
>   constexpr double kStep = 0.002;
>   least = f(o);
>   for (double t = kStep; t <= far; t += kStep) {
>     const double v = f(o + t * d);
>     least = std::min(least, v);
>     if (v >= 0.0) continue;
>     double lo = t - kStep;
>     double hi = t;
>     for (int k = 0; k < 60; ++k) {
>       const double mid = 0.5 * (lo + hi);
>       (f(o + mid * d) < 0.0 ? hi : lo) = mid;
>     }
>     return hi;
>   }
>   return -1.0;
> }
>
> TEST(Ray, AClickLandsOnTheSurfaceAndNeverGoesThroughAWall) {
>   std::mt19937_64 rng(44);
>   std::normal_distribution<double> normal;
>   std::uniform_real_distribution<double> unit(-1.0, 1.0);
>   const auto any_way = [&] {
>     const Vec3 v{normal(rng), normal(rng), normal(rng)};
>     return v / norm(v);
>   };
>   int rays = 0;
>   int hits = 0;
>   std::uint64_t steps = 0;
>   double worst = 0.0;
>   for (const Known& k : known()) {
>     const auto scene = load(k.file);
>     ASSERT_NE(scene, nullptr);
>     const auto field = scene->field();
>     ASSERT_NE(field, nullptr) << k.file;
>     for (int i = 0; i < 500; ++i, ++rays) {
>       const Vec3 from = k.centre + 3.0 * k.reach * any_way();
>       const Vec3 at = k.centre + k.reach * Vec3{unit(rng), unit(rng), unit(rng)};
>       const Vec3 way = (at - from) / norm(at - from);
>       const double far = 6.0 * k.reach;
>       double least = 0.0;
>       const double truth = walk(k.formula, from, way, far, least);
>       const fg::query::RayHit hit = fg::query::ray_cast(*field, from, 7.0 * way, far);
>       steps += hit.steps;
>       ASSERT_TRUE(hit.certain) << k.file << " ray " << i;
>       ASSERT_FALSE(hit.started_inside);
>       // A ray that only touches may count either way.
>       if (std::abs(least) < 1e-6) continue;
>       ASSERT_EQ(hit.hit, truth >= 0.0) << k.file << " ray " << i << " least " << least;
>       if (!hit.hit) continue;
>       ++hits;
>       ASSERT_LE(std::abs(k.formula(hit.point)), hit.within + 1e-12) << k.file << " ray " << i;
>       ASSERT_NEAR(hit.t, truth, 1e-5) << k.file << " ray " << i;
>       ASSERT_EQ(hit.sample.status, fg::eval::Status::Certified);
>       worst = std::max(worst, norm(hit.point - (from + truth * way)));
>     }
>   }
>   EXPECT_EQ(rays, 2000);
>   EXPECT_GT(hits, 800);
>   std::cout << "[ measured ] " << rays << " rays, " << hits << " hits, worst place " << worst
>             << " mm, steps per ray " << static_cast<double>(steps) / rays << "\n";
> }
>
> TEST(Ray, StartsInsideAndInAHollow) {
>   const auto scene = load("box_void.stp");
>   ASSERT_NE(scene, nullptr);
>   const auto field = scene->field();
>   // In the wall: the hit is the start.
>   const auto wall = fg::query::ray_cast(*field, {2, 15, 15}, {1, 0, 0}, 100.0);
>   EXPECT_TRUE(wall.hit);
>   EXPECT_TRUE(wall.started_inside);
>   EXPECT_EQ(wall.t, 0.0);
>   // In the hollow: the hit is the ball's wall, from within.
>   const auto hollow = fg::query::ray_cast(*field, {15, 15, 15}, {1, 0, 0}, 100.0);
>   EXPECT_TRUE(hollow.hit);
>   EXPECT_FALSE(hollow.started_inside);
>   EXPECT_NEAR(hollow.t, 8.0, 1e-5);
> }
>
> TEST(Ray, AlongAFaceAndNonsense) {
>   const auto scene = load("box.stp");
>   ASSERT_NE(scene, nullptr);
>   const auto field = scene->field();
>   // Just above the top, level with it: nothing is hit, or it says how far off the surface is.
>   for (const double above : {1e-3, 1e-5, 1e-7, 0.0}) {
>     const auto r = fg::query::ray_cast(*field, {-10, 15, 12.7 + above}, {1, 0, 0}, 100.0);
>     if (r.hit) {
>       EXPECT_LE(box(r.point, {0, 0, 0}, {40, 30.5, 12.7}), r.within + 1e-12) << above;
>       EXPECT_LE(r.within, above + 1e-4) << above;
>     } else {
>       EXPECT_GE(above, 1e-5);
>       EXPECT_TRUE(r.certain) << above;
>     }
>   }
>   const auto none = fg::query::ray_cast(*field, {-10, 15, 5}, {0, 0, 0}, 100.0);
>   EXPECT_FALSE(none.hit);
>   EXPECT_FALSE(none.certain);
>   const auto away = fg::query::ray_cast(*field, {-10, 15, 5}, {-1, 0, 0}, 1e9);
>   EXPECT_FALSE(away.hit);
>   EXPECT_TRUE(away.certain);
>   const auto near = fg::query::ray_cast(*field, {-10, 15, 5}, {1, 0, 0}, 9.0);
>   EXPECT_FALSE(near.hit);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Formula_10]] - `contains` [EXTRACTED]
- [[Known]] - `contains` [EXTRACTED]
- [[TEST()_26]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[box()_1]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[known()]] - `contains` [EXTRACTED]
- [[load()_1]] - `contains` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[string_122]] - `imports` [EXTRACTED]
- [[vector_129]] - `imports` [EXTRACTED]
- [[walk()_1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225