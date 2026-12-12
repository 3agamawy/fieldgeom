---
source_file: "bench/main.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# bench/main.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [bench/main.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/bench/main.cpp) · 127 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time
- 2026-12-05 · `29f2f83ea` · bench: time per answer for the bracket and the assembly
- 2026-12-03 · `f643d8ee6` · Build M0: CMake skeleton, test runner and empty benchmark harness

> [!abstract]- Full source (127 lines)
> ```cpp
> #include <algorithm>
> #include <chrono>
> #include <cmath>
> #include <cstdint>
> #include <memory>
> #include <random>
> #include <span>
> #include <stdexcept>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/process/stock.h"
> #include "fieldgeom/query/query.h"
> #include "fieldgeom/sweep/sweep.h"
> #include "harness.h"
>
> namespace {
>
> // How long one answer of an imported model takes (P2, reported without a gate): a batch of
> // seeded points in and around the model's box, through the engine's own batch job, on one thread.
> void probe_model(fg::bench::Context& ctx, const char* file) {
>   using Clock = std::chrono::steady_clock;
>   const auto seconds = [](Clock::time_point from) {
>     return std::chrono::duration<double>(Clock::now() - from).count();
>   };
>   const auto engine = fg::api::Engine::create();
>   const Clock::time_point load_start = Clock::now();
>   const auto load = engine->load_file(std::string(FG_BENCH_DATA_DIR) + "/step/" + file);
>   if (load->wait() != fg::api::JobState::Succeeded) {
>     throw std::runtime_error(std::string(file) + ": " + load->failure());
>   }
>   const std::shared_ptr<const fg::api::Scene> scene = load->scene();
>   const double load_seconds = seconds(load_start);
>   if (scene == nullptr || scene->program == nullptr || !scene->program->bounds.is_finite()) {
>     throw std::runtime_error(std::string(file) + " has no field in a box");
>   }
>
>   const fg::Box3 box = scene->program->bounds;
>   const fg::Vec3 size = box.hi - box.lo;
>   const double more = 0.2 * std::max({size.x, size.y, size.z});
>   std::mt19937_64 rng(0x5eed'be7c);
>   const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>   const int count = 20000;
>   std::vector<fg::Vec3> points;
>   for (int i = 0; i < count; ++i) {
>     const double x = box.lo.x - more + unit() * (size.x + 2.0 * more);
>     const double y = box.lo.y - more + unit() * (size.y + 2.0 * more);
>     const double z = box.lo.z - more + unit() * (size.z + 2.0 * more);
>     points.push_back({x, y, z});
>   }
>
>   const Clock::time_point eval_start = Clock::now();
>   const auto job = engine->evaluate(scene, points);
>   if (job->wait() != fg::api::JobState::Succeeded) {
>     throw std::runtime_error(std::string(file) + ": " + job->failure());
>   }
>   const double eval_seconds = seconds(eval_start);
>
>   int certified = 0;
>   double widest = 0.0;
>   for (const fg::eval::Sample& s : job->samples()) {
>     if (s.status == fg::eval::Status::Certified) {
>       ++certified;
>       widest = std::max(widest, s.error_bound);
>     }
>   }
>   ctx.metric("load", load_seconds * 1e3, "ms");
>   ctx.metric("points", count, "count");
>   ctx.metric("time_per_point", eval_seconds / count * 1e6, "us");
>   ctx.metric("certified", 100.0 * certified / count, "%");
>   ctx.metric("widest_certified_bound", widest, "mm");
>   ctx.no_accuracy(
>       "no reference is computed here: tests/face_set_test.cpp and "
>       "tests/assembly_test.cpp compare these answers with theirs");
> }
>
> // The cusp of C1 (docs/specs/C1.md): a cube of 20 mm, a ball end of radius 2 mm, 41 passes
> // 0.1 mm apart with the tip at z = 19. The certified height of the ridge between two passes,
> // against the closed form R - sqrt(R^2 - (s/2)^2). The search is timed apart from the making of
> // the stock.
> void cusp(fg::bench::Context& ctx) {
>   using Clock = std::chrono::steady_clock;
>   fg::graph::Graph g;
>   const fg::graph::NodeId box = g.add(fg::graph::Kind::Box, {}, {20.0, 20.0, 20.0});
>   const fg::graph::NodeId root = g.add(fg::graph::Kind::Transform, {box}, {10.0, 10.0, 10.0});
>   fg::process::Stock stock(g, root);
>   std::vector<fg::sweep::Move> moves;
>   for (int j = 0; j <= 40; ++j) {
>     const double y = 8.0 + 0.1 * j;
>     moves.push_back({{-4.0, y, 19.0}, {24.0, y, 19.0}});
>   }
>   std::string why;
>   if (!stock.cut(fg::sweep::ball_end(2.0, 10.0), moves, &why)) {
>     throw std::runtime_error("the cut was refused: " + why);
>   }
>   const fg::compile::Compiled compiled = stock.program();
>   if (compiled.program == nullptr) throw std::runtime_error("the stock has no field");
>
>   const fg::Box3 window{{5.0, 9.0, 18.5}, {15.0, 11.0, 20.5}};
>   const Clock::time_point start = Clock::now();
>   const fg::query::Highest h = fg::query::highest_point(*compiled.program, window, 1e-9);
>   const double search = std::chrono::duration<double>(Clock::now() - start).count();
>   if (!h.found || !h.complete) throw std::runtime_error("the height search did not finish");
>
>   const double closed_form = 0.000625097686779504;  // mm
>   ctx.metric("search", search * 1e3, "ms");
>   ctx.metric("boxes", static_cast<double>(h.boxes), "count");
>   ctx.metric("height_lo", (h.z.lo() - 19.0) * 1e6, "nm");
>   ctx.metric("height_hi", (h.z.hi() - 19.0) * 1e6, "nm");
>   ctx.metric("closed_form", closed_form * 1e6, "nm");
>   ctx.accuracy(std::fabs(h.z.mid() - 19.0 - closed_form), h.z.rad());
> }
>
> }  // namespace
>
> int main(int argc, char** argv) {
>   fg::bench::Registry registry;
>   // Benchmarks are added here, one registry.add(...) call each.
>   registry.add("p2.probe.bracket", [](fg::bench::Context& c) { probe_model(c, "bracket.stp"); });
>   registry.add("p2.probe.assembly",
>                [](fg::bench::Context& c) { probe_model(c, "assembly_nauo.stp"); });
>   registry.add("c1.cusp", cusp);
>   return fg::bench::run(registry, argc, argv);
> }
> ```
<!-- context:end -->

## Connections
- [[Memory_4]] - `imports` [EXTRACTED]
- [[Test bench.empty_harness with a filter that matches nothing the harness still writes a valid document]] - `references` [INFERRED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cusp()]] - `contains` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[harness.h]] - `imports` [EXTRACTED]
- [[main()_7]] - `contains` [EXTRACTED]
- [[probe_model()]] - `contains` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[span_51]] - `imports` [EXTRACTED]
- [[stdexcept]] - `imports` [EXTRACTED]
- [[stock.h]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[sweep.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185