---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# mesh_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/mesh_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp) · 404 lines

Recent commits:

- 2026-12-10 · `7377b1b0a` · drawing: no piece of a question is full of the points that take long
- 2026-12-09 · `2d14c9c46` · Drawing: time each step, an honest bar, a picture on the way
- 2026-12-08 · `a2c00703d` · mesh: cut triangles where one face runs smoothly into the next
- 2026-12-06 · `fb17f2e1c` · mesh: the surface of a field as triangles, checked against the field

Opening comment:

```cpp
// The drawn surface of a field (fieldgeom/mesh): docs/specs/P2.md, criterion 39.
```

> [!abstract]- Full source (404 lines)
> ```cpp
> // The drawn surface of a field (fieldgeom/mesh): docs/specs/P2.md, criterion 39.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <array>
> #include <chrono>
> #include <cmath>
> #include <cstdint>
> #include <iostream>
> #include <limits>
> #include <map>
> #include <memory>
> #include <random>
> #include <span>
> #include <string>
> #include <thread>
> #include <utility>
> #include <vector>
>
> #include "brep_support.h"
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/mesh/surface.h"
> #include "fieldgeom/query/query.h"
>
> namespace {
>
> using fg::Vec3;
> using fg::mesh::Surface;
>
> std::string shape(const std::string& name) {
>   return std::string(FG_TEST_DATA_DIR) + "/shape/" + name;
> }
>
> struct Drawn {
>   std::unique_ptr<fg::api::Engine> engine;
>   std::shared_ptr<const fg::api::Scene> scene;
>   Surface surface;
> };
> Drawn draw(const std::string& path, unsigned threads = std::thread::hardware_concurrency()) {
>   Drawn out;
>   fg::api::EngineConfig config;
>   config.threads = threads;
>   out.engine = fg::api::Engine::create(config);
>   const auto load = out.engine->load_file(path);
>   EXPECT_EQ(load->wait(), fg::api::JobState::Succeeded) << load->failure();
>   out.scene = load->scene();
>   const auto job = out.engine->surface(out.scene);
>   EXPECT_EQ(job->wait(), fg::api::JobState::Succeeded) << job->failure();
>   out.surface = job->surface();
>   return out;
> }
>
> // An upper bound of the distance from p to the true surface: the engine's certified distance, at
> // p or at a point it is led to from there. Where nothing is certified (two faces coincide, or the
> // point is on an edge): one point that is certainly inside and one that is certainly outside,
> // both within `reach`.
> double distance_to_true(const fg::compile::Program& program, Vec3 p, double reach) {
>   Vec3 q = p;
>   for (int step = 0; step < 8; ++step) {
>     const fg::eval::Sample s = fg::query::probe(program, q);
>     if (s.status == fg::eval::Status::Certified) {
>       return norm(p - q) + std::abs(s.value) + s.error_bound;
>     }
>     q = q - s.value * s.gradient;
>   }
>   std::mt19937_64 rng(1);
>   std::normal_distribution<double> any;
>   bool inside = false;
>   bool outside = false;
>   for (int k = 0; k < 64 && !(inside && outside); ++k) {
>     const Vec3 d{any(rng), any(rng), any(rng)};
>     const fg::eval::Sample s = fg::query::probe(program, q + (0.999 * reach / norm(d)) * d);
>     inside = inside || s.value < -s.error_bound;
>     outside = outside || s.value > s.error_bound;
>   }
>   return inside && outside ? norm(p - q) + reach : std::numeric_limits<double>::infinity();
> }
>
> double distance_to_triangle(Vec3 p, Vec3 a, Vec3 b, Vec3 c) {
>   const auto to_side = [&](Vec3 u, Vec3 v) {
>     const Vec3 d = v - u;
>     const double l2 = dot(d, d);
>     const double t = l2 > 0 ? std::clamp(dot(p - u, d) / l2, 0.0, 1.0) : 0.0;
>     return norm(p - u - t * d);
>   };
>   double best = std::min({to_side(a, b), to_side(b, c), to_side(c, a)});
>   const Vec3 n = cross(b - a, c - a);
>   const double area = norm(n);
>   if (area > 0 && dot(cross(b - a, p - a), n) >= 0 && dot(cross(c - b, p - b), n) >= 0 &&
>       dot(cross(a - c, p - c), n) >= 0) {
>     best = std::min(best, std::abs(dot(p - a, n)) / area);
>   }
>   return best;
> }
>
> struct Triangle {
>   Vec3 a, b, c;
> };
> Triangle triangle(const Surface& s, std::size_t t) {
>   return {s.points[s.triangles[3 * t]], s.points[s.triangles[3 * t + 1]],
>           s.points[s.triangles[3 * t + 2]]};
> }
>
> // Seeded points spread evenly over the drawn area, each with its distance to the true surface.
> double farthest_drawn_point(const Drawn& d, std::size_t count) {
>   const Surface& s = d.surface;
>   std::vector<double> area(s.triangles.size() / 3);
>   for (std::size_t t = 0; t < area.size(); ++t) {
>     const Triangle k = triangle(s, t);
>     area[t] = norm(cross(k.b - k.a, k.c - k.a));
>   }
>   std::mt19937_64 rng(20261206);
>   std::discrete_distribution<std::size_t> pick(area.begin(), area.end());
>   std::uniform_real_distribution<double> unit(0.0, 1.0);
>   double worst = 0.0;
>   for (std::size_t i = 0; i < count; ++i) {
>     const Triangle k = triangle(s, pick(rng));
>     double u = unit(rng);
>     double v = unit(rng);
>     if (u + v > 1.0) {
>       u = 1.0 - u;
>       v = 1.0 - v;
>     }
>     const Vec3 p = k.a + u * (k.b - k.a) + v * (k.c - k.a);
>     worst = std::max(worst, distance_to_true(*d.scene->program, p, 0.01 * s.tolerance));
>   }
>   return worst;
> }
>
> // The reverse: seeded points of the true surface, each with its distance to the drawn one.
> double farthest_true_point(const Drawn& d, std::size_t count) {
>   const Surface& s = d.surface;
>   const fg::Box3 box = d.scene->program->bounds;
>   std::mt19937_64 rng(7);
>   std::uniform_real_distribution<double> unit(-0.05, 1.05);
>   double worst = 0.0;
>   std::size_t found = 0;
>   for (std::size_t i = 0; i < 40 * count && found < count; ++i) {
>     const Vec3 p =
>         box.lo + Vec3{unit(rng) * (box.hi.x - box.lo.x), unit(rng) * (box.hi.y - box.lo.y),
>                       unit(rng) * (box.hi.z - box.lo.z)};
>     const fg::query::Closest c = fg::query::closest_point(*d.scene->program, p);
>     if (!c.found) continue;
>     ++found;
>     double best = std::numeric_limits<double>::infinity();
>     for (std::size_t t = 0; t < s.triangles.size() / 3; ++t) {
>       const Triangle k = triangle(s, t);
>       best = std::min(best, distance_to_triangle(c.point, k.a, k.b, k.c));
>     }
>     worst = std::max(worst, best + c.point_error);
>   }
>   EXPECT_EQ(found, count);
>   return worst;
> }
>
> // Every side of a triangle is used once in each direction: the surface is closed. Corners that
> // stand in one place count as one.
> std::size_t open_sides(const Surface& s) {
>   std::map<std::array<double, 3>, std::uint32_t> places;
>   std::vector<std::uint32_t> at(s.points.size());
>   for (std::size_t i = 0; i < s.points.size(); ++i) {
>     const Vec3& p = s.points[i];
>     at[i] = places.try_emplace({p.x, p.y, p.z}, static_cast<std::uint32_t>(places.size()))
>                 .first->second;
>   }
>   std::map<std::pair<std::uint32_t, std::uint32_t>, int> sides;
>   for (std::size_t t = 0; t + 2 < s.triangles.size(); t += 3) {
>     for (int k = 0; k < 3; ++k) {
>       const std::uint32_t a = at[s.triangles[t + k]];
>       const std::uint32_t b = at[s.triangles[t + (k + 1) % 3]];
>       if (a == b) continue;
>       sides[{std::min(a, b), std::max(a, b)}] += a < b ? 1 : -1;
>     }
>   }
>   return static_cast<std::size_t>(
>       std::count_if(sides.begin(), sides.end(), [](const auto& e) { return e.second != 0; }));
> }
>
> double volume(const Surface& s) {
>   double six = 0.0;
>   for (std::size_t t = 0; t < s.triangles.size() / 3; ++t) {
>     const Triangle k = triangle(s, t);
>     six += dot(k.a, cross(k.b, k.c));
>   }
>   return six / 6.0;
> }
>
> void print(const std::string& name, const Surface& s) {
>   std::cout << "[ surface  ] " << name << ": " << s.triangles.size() / 3 << " triangles, "
>             << s.points.size() << " corners, tolerance " << s.tolerance << " mm, " << s.probed
>             << " points probed, farthest " << s.farthest << " mm, smallest cell " << s.smallest_cell
>             << " mm, suspect " << s.suspect << "\n";
> }
>
> // Criterion 39, on the two shapes it names and on the smallest one.
> TEST(Mesh, TheDrawnSurfaceIsWithinItsToleranceOfTheTrueOneAndNothingIsMissing) {
>   for (const char* name :
>        {"block_with_hole.shape.json", "demo_block.shape.json", "rc_chassis.shape.json"}) {
>     SCOPED_TRACE(name);
>     const Drawn d = draw(shape(name));
>     const Surface& s = d.surface;
>     print(name, s);
>     ASSERT_FALSE(s.triangles.empty()) << s.note;
>     ASSERT_EQ(s.points.size(), s.normals.size());
>     ASSERT_EQ(s.points.size(), s.patch.size());
>     EXPECT_EQ(s.suspect, 0u);
>     EXPECT_EQ(s.no_bound, 0u);
>     EXPECT_EQ(s.open, 0u);
>     EXPECT_FALSE(s.limited);
>     EXPECT_LE(s.farthest, s.tolerance);
>     EXPECT_EQ(open_sides(s), 0u);
>     for (const std::uint32_t k : s.patch) ASSERT_LT(k, s.patches.size());
>     for (const Vec3& n : s.normals) ASSERT_NEAR(norm(n), 1.0, 1e-9);
>
>     const std::size_t count = fg::test::full_tier() ? 100'000 : 2'000;
>     const double drawn = farthest_drawn_point(d, count);
>     const double missing = farthest_true_point(d, fg::test::full_tier() ? 5'000 : 200);
>     std::cout << "[ surface  ]   " << count << " seeded points of the drawn surface: farthest "
>               << drawn << " mm; seeded points of the true one: farthest " << missing << " mm\n";
>     EXPECT_LE(drawn, s.tolerance);
>     EXPECT_LE(missing, 2.0 * s.tolerance);
>   }
> }
>
> // Sizes that can be worked out by hand: 60 x 40 x 20, two holes of 8, a pocket 30 x 16 x 4.
> TEST(Mesh, TheDemoBlockEnclosesItsVolume) {
>   const Drawn d = draw(shape("demo_block.shape.json"));
>   const double pi = 3.14159265358979323846;
>   const double exact = 60.0 * 40 * 20 - 2 * pi * 16 * 20 - 30.0 * 16 * 4;
>   EXPECT_NEAR(volume(d.surface), exact, 1e-3 * exact);
> }
>
> // Normals point out of the material: a short step along one is outside, against it inside.
> TEST(Mesh, NormalsPointOutOfTheMaterial) {
>   const Drawn d = draw(shape("demo_block.shape.json"));
>   const Surface& s = d.surface;
>   std::size_t wrong = 0;
>   for (std::size_t t = 0; t < s.triangles.size() / 3; ++t) {
>     const Triangle k = triangle(s, t);
>     const Vec3 n = cross(k.b - k.a, k.c - k.a);
>     if (norm(n) < 1e-6) continue;  // a sliver
>     for (int c = 0; c < 3; ++c) wrong += dot(n, s.normals[s.triangles[3 * t + c]]) < 0.0 ? 1 : 0;
>   }
>   EXPECT_EQ(wrong, 0u);
> }
>
> // Where one face runs smoothly into the next there is no edge for the triangles to follow. They are
> // cut there, so that a face has its own colour up to its end and not beyond.
> TEST(Mesh, ATriangleCarriesTheFaceItLiesOn) {
>   for (const std::string& path :
>        {shape("milled_part.shape.json"), std::string(FG_TEST_DATA_DIR) + "/step/bracket.stp"}) {
>     const Drawn d = draw(path);
>     const Surface& s = d.surface;
>     ASSERT_FALSE(s.triangles.empty());
>     std::mt19937_64 rng(7);
>     std::uniform_real_distribution<double> u(0.05, 1.0);
>     double all = 0.0;
>     double wrong = 0.0;
>     const auto field = d.scene->field();
>     for (std::size_t i = 0; i < s.triangles.size(); i += 21) {
>       const std::uint32_t* c = &s.triangles[i];
>       const Vec3& a = s.points[c[0]];
>       const Vec3 n = cross(s.points[c[1]] - a, s.points[c[2]] - a);
>       const double w[3] = {u(rng), u(rng), u(rng)};
>       const Vec3 at =
>           (w[0] * a + w[1] * s.points[c[1]] + w[2] * s.points[c[2]]) / (w[0] + w[1] + w[2]);
>       const fg::eval::Sample there = fg::query::probe(*field, at);
>       all += 0.5 * norm(n);
>       if (there.patch != s.patches[s.patch[c[0]]]) wrong += 0.5 * norm(n);
>       ASSERT_EQ(s.patch[c[0]], s.patch[c[1]]);
>       ASSERT_EQ(s.patch[c[0]], s.patch[c[2]]);
>     }
>     std::cout << "[ measured ] " << path.substr(path.find_last_of('/') + 1) << ": "
>               << s.triangles.size() / 3 << " triangles, " << 100.0 * wrong / all
>               << "% of the area with a neighbour's face\n";
>     EXPECT_LT(wrong / all, 0.0005);
>   }
> }
>
> TEST(Mesh, TheSameWhateverTheNumberOfThreads) {
>   const Surface a = draw(shape("demo_block.shape.json"), 1).surface;
>   const Surface b = draw(shape("demo_block.shape.json"), 7).surface;
>   EXPECT_EQ(a.points, b.points);
>   EXPECT_EQ(a.normals, b.normals);
>   EXPECT_EQ(a.triangles, b.triangles);
> }
>
> // A shape 123 km long with a ball of 1.3 mm in it: what cannot be resolved must not hang, and
> // must not be claimed.
> TEST(Mesh, AHopelessShapeEndsAndClaimsNothingWrong) {
>   const Drawn d = draw(shape("one_of_everything.shape.json"));
>   const Surface& s = d.surface;
>   print("one_of_everything", s);
>   if (s.suspect == 0 && s.no_bound == 0) EXPECT_LE(s.farthest, s.tolerance);
> }
>
> TEST(Mesh, AShapeWithoutAnEndHasNoSurfaceAndSaysWhy) {
>   fg::graph::Graph g;
>   const fg::graph::NodeId plane = g.add(fg::graph::Kind::Plane, {}, {0.0, 0.0, 1.0, 0.0});
>   const fg::compile::Compiled c = fg::compile::compile(g, plane);
>   ASSERT_NE(c.program, nullptr);
>   const auto evaluator = fg::eval::make_reference_evaluator(c.program);
>   const Surface s = fg::mesh::extract(*c.program, *evaluator, {}, fg::null_job_context());
>   EXPECT_TRUE(s.triangles.empty());
>   EXPECT_NE(s.note.find("no end"), std::string::npos) << s.note;
> }
>
> // plans/VIEWER_FIXES.md, item 8. The bar of a drawing never goes back and names its round; a
> // picture after every round (asked for at once here) leaves the finished surface as it is; and
> // the time of each step is counted.
> struct Watched final : fg::JobContext {
>   std::vector<std::pair<std::string, double>> said;
>   void report(std::string_view stage, double fraction) override {
>     said.emplace_back(std::string(stage), fraction);
>   }
>   bool cancelled() const override { return false; }
> };
>
> TEST(Mesh, TheBarNeverGoesBackAndPicturesChangeNothing) {
>   // A part that takes six rounds (a torus, a rounded cylinder and a banded sphere take one).
>   const auto engine = fg::api::Engine::create();
>   const auto load = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/step/milled_part.stp");
>   ASSERT_EQ(load->wait(), fg::api::JobState::Succeeded) << load->failure();
>   const auto program = load->scene()->field();
>   const auto evaluator = fg::eval::make_reference_evaluator(program, 4);
>   const Surface plain = fg::mesh::extract(*program, *evaluator, {}, fg::null_job_context());
>   fg::mesh::SurfaceOptions options;
>   std::vector<Surface> pictures;
>   options.on_round = [&](Surface s) { pictures.push_back(std::move(s)); };
>   options.first_picture = 0.0;
>   options.picture_every = 0.0;
>   Watched bar;
>   const Surface s = fg::mesh::extract(*program, *evaluator, options, bar);
>   EXPECT_EQ(s.points, plain.points);
>   EXPECT_EQ(s.normals, plain.normals);
>   EXPECT_EQ(s.triangles, plain.triangles);
>   ASSERT_GE(s.times.rounds, 2);
>   // None after the last round; one after a round that found nothing to split further.
>   EXPECT_GE(pictures.size(), static_cast<std::size_t>(s.times.rounds - 1));
>   EXPECT_LE(pictures.size(), static_cast<std::size_t>(s.times.rounds));
>   for (const Surface& p : pictures) EXPECT_FALSE(p.triangles.empty());
>   ASSERT_FALSE(bar.said.empty());
>   double before = 0.0;
>   bool named = false;
>   for (const auto& [stage, fraction] : bar.said) {
>     EXPECT_GE(fraction, before) << stage;
>     EXPECT_LE(fraction, 1.0) << stage;
>     before = fraction;
>     named = named || stage.starts_with("round 2: ");
>   }
>   EXPECT_TRUE(named);
>   const fg::mesh::SurfaceTimes& t = s.times;
>   EXPECT_GT(t.crossings + t.corners + t.triangles + t.check, 0.0);
>   EXPECT_LE(t.field, t.grow + t.crossings + t.corners + t.triangles + t.check + t.write);
>   std::cout << "[ measured ] " << s.times.rounds << " rounds, " << pictures.size() << " pictures, "
>             << bar.said.size() << " reports of the bar\n";
> }
>
> // plans/P6.md, item 7. The bar moves after each piece of a question, and the pieces are cut by the
> // time the points took so far. Where points that take long lie together, as near a freeform face,
> // no piece may be full of them.
> struct SlowOnOneSide final : fg::eval::Evaluator {
>   static constexpr double kSeconds = 1.2e-4;  // for a point on the slow side
>   const fg::eval::Evaluator& within;
>   double from;                 // the x where the slow side begins
>   mutable double longest = 0;  // seconds one call took for its slow points
>   mutable std::size_t slow_points = 0;
>   mutable std::size_t calls = 0;
>   SlowOnOneSide(const fg::eval::Evaluator& e, double x) : within(e), from(x) {}
>   void eval(std::span<const Vec3> points, const fg::eval::EvalOptions& options,
>             std::span<fg::eval::Sample> out) const override {
>     const auto slow = static_cast<std::size_t>(
>         std::count_if(points.begin(), points.end(), [&](const Vec3& p) { return p.x > from; }));
>     const double seconds = kSeconds * static_cast<double>(slow);
>     std::this_thread::sleep_for(std::chrono::duration<double>(seconds));
>     longest = std::max(longest, seconds);
>     slow_points += slow;
>     ++calls;
>     within.eval(points, options, out);
>   }
>   void range(std::span<const fg::Box3> boxes, std::span<fg::eval::Range> out) const override {
>     within.range(boxes, out);
>   }
>   std::size_t batch() const override { return std::size_t{1} << 14; }
> };
>
> TEST(Mesh, TheBarMovesWherePointsThatTakeLongLieTogether) {
>   const auto engine = fg::api::Engine::create();
>   const auto load = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/step/milled_part.stp");
>   ASSERT_EQ(load->wait(), fg::api::JobState::Succeeded) << load->failure();
>   const auto program = load->scene()->field();
>   const auto evaluator = fg::eval::make_reference_evaluator(program, 4);
>   const fg::Box3 box = program->bounds;
>   const SlowOnOneSide slow(*evaluator, box.lo.x + 0.75 * (box.hi.x - box.lo.x));
>   fg::mesh::SurfaceOptions options;
>   options.tolerance = 1e-3 * norm(box.hi - box.lo);  // coarse: the points cost time here
>   const Surface s = fg::mesh::extract(*program, slow, options, fg::null_job_context());
>   EXPECT_FALSE(s.triangles.empty());
>   EXPECT_LE(slow.longest, 0.75);
>   std::cout << "[ measured ] " << slow.slow_points << " slow points in " << slow.calls
>             << " pieces, the longest piece " << slow.longest << " s\n";
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Array_14]] - `imports` [EXTRACTED]
- [[Drawn]] - `contains` [EXTRACTED]
- [[Memory_5]] - `imports` [EXTRACTED]
- [[SlowOnOneSide]] - `contains` [EXTRACTED]
- [[TEST()_39]] - `contains` [EXTRACTED]
- [[Triangle]] - `contains` [EXTRACTED]
- [[Watched]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[distance_to_triangle()_1]] - `contains` [EXTRACTED]
- [[distance_to_true()]] - `contains` [EXTRACTED]
- [[draw()_2]] - `contains` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[farthest_drawn_point()]] - `contains` [EXTRACTED]
- [[farthest_true_point()]] - `contains` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[map_20]] - `imports` [EXTRACTED]
- [[open_sides()_1]] - `contains` [EXTRACTED]
- [[print()_2]] - `contains` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[shape()_2]] - `contains` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[surface.h]] - `imports` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[triangle()_1]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]
- [[volume()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225