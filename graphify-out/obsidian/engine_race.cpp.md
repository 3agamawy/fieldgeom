---
source_file: "bench/engine_race.cpp"
type: "code"
community: "Community 228"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_228
---

# engine_race.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [bench/engine_race.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/bench/engine_race.cpp) · 221 lines

Recent commits:

- 2026-12-07 · `890eb22b3` · A design is answered by its formula first, and its table is made when needed
- 2026-12-07 · `a3f72ff5c` · Bench: fieldgeom against Open CASCADE and CadQuery

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Our half of the comparison with Open CASCADE (tools/race.py, docs/reports/RACE.md): for every
// file the seconds to open it, to bring it to the GPU, to answer the points in <folder>/<name>.pts
// and to make the triangles for the picture. Each is the middle one of three runs, except the
// triangles, which are made once. `both_cpu` and `both_gpu` are opening and answering on a scene
// that is new each time: what a design has to work out for its first question is in them, and not
// in the others. `left`: points that the GPU left to the processor. `table`: some of them needed
// the faces of the design. `alone_gpu` is `both_gpu` with the formula alone, which is certain of
// the distance at `alone_sure` points and has the side and a safe bound at the others.
//
//   fg_engine_race <folder> <threads> <file> ...     one line of JSON for each file
//
// With "-" as the folder it makes its own points and leaves out the picture on the processor: that
// is how speedtest/run.ps1 compares two GPUs. It also has to know how fast the processor is:
//
//   fg_engine_race --processor <threads> <design> <solid>     seconds on one thread and on all
```

> [!abstract]- Full source (221 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Our half of the comparison with Open CASCADE (tools/race.py, docs/reports/RACE.md): for every
> // file the seconds to open it, to bring it to the GPU, to answer the points in <folder>/<name>.pts
> // and to make the triangles for the picture. Each is the middle one of three runs, except the
> // triangles, which are made once. `both_cpu` and `both_gpu` are opening and answering on a scene
> // that is new each time: what a design has to work out for its first question is in them, and not
> // in the others. `left`: points that the GPU left to the processor. `table`: some of them needed
> // the faces of the design. `alone_gpu` is `both_gpu` with the formula alone, which is certain of
> // the distance at `alone_sure` points and has the side and a safe bound at the others.
> //
> //   fg_engine_race <folder> <threads> <file> ...     one line of JSON for each file
> //
> // With "-" as the folder it makes its own points and leaves out the picture on the processor: that
> // is how speedtest/run.ps1 compares two GPUs. It also has to know how fast the processor is:
> //
> //   fg_engine_race --processor <threads> <design> <solid>     seconds on one thread and on all
> #include <algorithm>
> #include <array>
> #include <chrono>
> #include <cstdio>
> #include <cstdlib>
> #include <filesystem>
> #include <fstream>
> #include <random>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
>
> namespace {
>
> using Clock = std::chrono::steady_clock;
> using fg::api::JobState;
>
> template <class Work>
> double once(const Work& work) {
>   const Clock::time_point start = Clock::now();
>   work();
>   return std::chrono::duration<double>(Clock::now() - start).count();
> }
>
> template <class Work>
> double middle_of_three(const Work& work) {
>   std::array<double, 3> t{once(work), once(work), once(work)};
>   std::sort(t.begin(), t.end());
>   return t[1];
> }
>
> std::vector<fg::Vec3> read_points(const std::string& path) {
>   std::ifstream in(path, std::ios::binary | std::ios::ate);
>   std::vector<fg::Vec3> out(in ? static_cast<std::size_t>(in.tellg()) / sizeof(fg::Vec3) : 0);
>   in.seekg(0);
>   in.read(reinterpret_cast<char*>(out.data()),
>           static_cast<std::streamsize>(out.size() * sizeof(fg::Vec3)));
>   return out;
> }
>
> // Points in the box and a fifth of its size around it, the same ones every time.
> std::vector<fg::Vec3> make_points(const fg::Box3& box, std::size_t count) {
>   std::mt19937_64 rng(0x5eed'4ace);
>   const auto unit = [&rng] { return 1.4 * static_cast<double>(rng() >> 11) * 0x1.0p-53 - 0.2; };
>   std::vector<fg::Vec3> out(count);
>   for (fg::Vec3& p : out) {
>     const fg::Vec3 size = box.hi - box.lo;
>     const double x = unit();
>     const double y = unit();
>     const double z = unit();
>     p = box.lo + fg::Vec3{x * size.x, y * size.y, z * size.z};
>   }
>   return out;
> }
>
> // One thread works out the faces of a design, all threads answer distances to a solid.
> int processor(unsigned threads, const std::string& design, const std::string& solid) {
>   fg::api::EngineConfig config;
>   config.threads = threads;
>   const auto engine = fg::api::Engine::create(config);
>   const double one = middle_of_three([&] { engine->load_file(design)->wait(); });
>   const auto load = engine->load_file(solid);
>   load->wait();
>   if (load->scene() == nullptr || load->scene()->program == nullptr) return 1;
>   const auto points = make_points(load->scene()->program->bounds, 50000);
>   const double all = middle_of_three([&] { engine->evaluate(load->scene(), points)->wait(); });
>   std::printf("{\"one\": %.6g, \"all\": %.6g}\n", one, all);
>   return 0;
> }
>
> }  // namespace
>
> int main(int argc, char** argv) {
>   if (argc < 4) {
>     std::fprintf(stderr, "fg_engine_race <folder> <threads> <file> ...\n");
>     return 1;
>   }
>   const std::string folder = argv[1];
>   if (folder == "--processor") {
>     return argc < 5 ? 1
>                     : processor(static_cast<unsigned>(std::max(1, std::atoi(argv[2]))), argv[3],
>                                 argv[4]);
>   }
>   const bool alone = folder == "-";
>   fg::api::EngineConfig config;
>   config.threads = static_cast<unsigned>(std::max(1, std::atoi(argv[2])));
>   const auto cpu = fg::api::Engine::create(config);
>   config.gpu = true;
>   const auto gpu = fg::api::Engine::create(config);
>   bool warm = false;
>   for (int a = 3; a < argc; ++a) {
>     const std::filesystem::path file = argv[a];
>     const std::string name = file.stem().string();
>     std::shared_ptr<const fg::api::Scene> scene;
>     const auto open = [&] {
>       const auto job = cpu->load_file(file.string());
>       job->wait();
>       scene = job->scene();
>     };
>     const double opening = middle_of_three(open);
>     std::vector<fg::Vec3> points;
>     if (!alone) {
>       points = read_points(folder + "/" + name.substr(0, name.find(".shape")) + ".pts");
>     } else if (scene != nullptr && scene->program != nullptr) {
>       points = make_points(scene->program->bounds, 10000);
>     }
>     if (scene == nullptr || scene->program == nullptr || points.empty()) {
>       std::printf("{\"name\": \"%s\", \"ok\": false}\n", name.c_str());
>       continue;
>     }
>     fg::eval::EvalOptions quick;
>     quick.within_mm = 1e-3;
>     if (!warm) {  // starting the GPU is not part of any job
>       gpu->evaluate(scene, points, quick)->wait();
>       warm = true;
>     }
>     // A scene that is opened again is new to the GPU.
>     std::array<double, 3> preparing{};
>     bool used = true;
>     std::size_t left = 0;
>     std::size_t run = 0;
>     const double both_gpu = middle_of_three([&] {
>       open();
>       const auto job = gpu->evaluate(scene, points, quick);
>       job->wait();
>       preparing[run++] = job->gpu().preparing;
>       used = used && job->gpu().used;
>       left = job->gpu().left;
>     });
>     std::sort(preparing.begin(), preparing.end());
>     const bool table = scene->faces != nullptr && scene->faces->asked();
>     std::size_t alone_sure = 0;
>     const double alone_gpu = middle_of_three([&] {
>       open();
>       fg::eval::EvalOptions bound = quick;
>       bound.certify = fg::eval::Certify::None;
>       const auto job = gpu->evaluate(scene, points, bound);
>       job->wait();
>       alone_sure = static_cast<std::size_t>(
>           std::count_if(job->samples().begin(), job->samples().end(),
>                         [](const auto& s) { return s.status == fg::eval::Status::Certified; }));
>     });
>     const double both_cpu = middle_of_three([&] {
>       open();
>       cpu->evaluate(scene, points)->wait();
>     });
>
>     std::vector<fg::eval::Sample> slow;
>     std::vector<fg::eval::Sample> fast;
>     const auto ask = [&](const auto& engine, const fg::eval::EvalOptions& options, auto& out) {
>       const auto job = engine->evaluate(scene, points, options);
>       job->wait();
>       out.assign(job->samples().begin(), job->samples().end());
>     };
>     const double cpu_asking = middle_of_three([&] { ask(cpu, {}, slow); });
>     const double gpu_asking = middle_of_three([&] { ask(gpu, quick, fast); });
>     std::size_t triangles = 0;
>     double tolerance = 0.0;
>     double farthest = 0.0;
>     std::size_t suspect = 0;
>     const auto draw = [&](const auto& engine) {
>       const auto job = engine->surface(scene);
>       if (job->wait() != JobState::Succeeded) return;
>       triangles = job->surface().triangles.size() / 3;
>       tolerance = job->surface().tolerance;
>       farthest = job->surface().farthest;
>       suspect = static_cast<std::size_t>(job->surface().suspect);
>     };
>     open();
>     const double cpu_drawing = alone ? 0.0 : once([&] { draw(cpu); });
>     open();
>     const double gpu_drawing = once([&] { draw(gpu); });
>
>     // 100 times the points, for the GPU only: it is made for many.
>     std::vector<fg::Vec3> many;
>     for (int k = 0; k < 100; ++k) many.insert(many.end(), points.begin(), points.end());
>     const double gpu_many = middle_of_three([&] { gpu->evaluate(scene, many, quick)->wait(); });
>
>     std::size_t sure = 0;
>     std::ofstream answers;
>     if (!alone) answers.open(folder + "/" + name + ".ans", std::ios::binary);
>     for (std::size_t k = 0; k < points.size(); ++k) {
>       const bool both = slow[k].status == fg::eval::Status::Certified &&
>                         fast[k].status == fg::eval::Status::Certified;
>       sure += both ? 1 : 0;
>       const std::array<double, 3> row{slow[k].value, fast[k].value, both ? 1.0 : 0.0};
>       if (!alone) answers.write(reinterpret_cast<const char*>(row.data()), sizeof row);
>     }
>     std::printf(
>         "{\"name\": \"%s\", \"ok\": true, \"gpu\": %s, \"points\": %zu, \"sure\": %zu, "
>         "\"open\": %.6g, \"prepare\": %.6g, \"ask_cpu\": %.6g, \"ask_gpu\": %.6g, "
>         "\"ask_gpu_100x\": %.6g, \"draw_cpu\": %.6g, \"draw_gpu\": %.6g, \"triangles\": %zu, "
>         "\"tolerance\": %.6g, \"both_cpu\": %.6g, \"both_gpu\": %.6g, \"left\": %zu, "
>         "\"table\": %s, \"farthest\": %.6g, \"suspect\": %zu, \"alone_gpu\": %.6g, \"alone_sure\": "
>         "%zu}\n",
>         name.c_str(), used ? "true" : "false", points.size(), sure, opening, preparing[1],
>         cpu_asking, gpu_asking, gpu_many, cpu_drawing, gpu_drawing, triangles, tolerance, both_cpu,
>         both_gpu, left, table ? "true" : "false", farthest, suspect, alone_gpu, alone_sure);
>     std::fflush(stdout);
>   }
>   return 0;
> }
> ```
<!-- context:end -->

## Connections
- [[Array_11]] - `imports` [EXTRACTED]
- [[Clock_10]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[filesystem]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[main()_8]] - `contains` [EXTRACTED]
- [[make_points()_1]] - `contains` [EXTRACTED]
- [[middle_of_three()]] - `contains` [EXTRACTED]
- [[once()]] - `contains` [EXTRACTED]
- [[processor()]] - `contains` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[read_points()_1]] - `contains` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_228