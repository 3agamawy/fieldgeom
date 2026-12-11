---
source_file: "bench/main.cpp"
type: "code"
community: "Community 310"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_310
---

# bench/main.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [bench/main.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/bench/main.cpp) · 84 lines

Recent commits:

- 2026-12-05 · `29f2f83ea` · bench: time per answer for the bracket and the assembly
- 2026-12-03 · `f643d8ee6` · Build M0: CMake skeleton, test runner and empty benchmark harness

> [!abstract]- Full source (84 lines)
> ```cpp
> #include <algorithm>
> #include <chrono>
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
> }  // namespace
>
> int main(int argc, char** argv) {
>   fg::bench::Registry registry;
>   // Benchmarks are added here, one registry.add(...) call each.
>   registry.add("p2.probe.bracket", [](fg::bench::Context& c) { probe_model(c, "bracket.stp"); });
>   registry.add("p2.probe.assembly",
>                [](fg::bench::Context& c) { probe_model(c, "assembly_nauo.stp"); });
>   return fg::bench::run(registry, argc, argv);
> }
> ```
<!-- context:end -->

## Connections
- [[Memory_6]] - `imports` [EXTRACTED]
- [[Test bench.empty_harness with a filter that matches nothing the harness still writes a valid document]] - `references` [INFERRED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[harness.h]] - `imports` [EXTRACTED]
- [[main()_10]] - `contains` [EXTRACTED]
- [[probe_model()]] - `contains` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[span_34]] - `imports` [EXTRACTED]
- [[stdexcept]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_310