---
source_file: "bench/engine_race.cpp"
type: "code"
community: "Community 228"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_228
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine_race.cpp]] · [bench/engine_race.cpp:88](vscode://file/C:/Users/3agamawy/fieldgeom/bench/engine_race.cpp:88)

```cpp
int main(int argc, char** argv) {
  if (argc < 4) {
    std::fprintf(stderr, "fg_engine_race <folder> <threads> <file> ...\n");
    return 1;
  }
  const std::string folder = argv[1];
  if (folder == "--processor") {
    return argc < 5 ? 1
                    : processor(static_cast<unsigned>(std::max(1, std::atoi(argv[2]))), argv[3],
                                argv[4]);
  }
  const bool alone = folder == "-";
  fg::api::EngineConfig config;
  config.threads = static_cast<unsigned>(std::max(1, std::atoi(argv[2])));
  const auto cpu = fg::api::Engine::create(config);
  config.gpu = true;
  const auto gpu = fg::api::Engine::create(config);
  bool warm = false;
  for (int a = 3; a < argc; ++a) {
    const std::filesystem::path file = argv[a];
    const std::string name = file.stem().string();
    std::shared_ptr<const fg::api::Scene> scene;
    const auto open = [&] {
      const auto job = cpu->load_file(file.string());
      job->wait();
      scene = job->scene();
    };
    const double opening = middle_of_three(open);
    std::vector<fg::Vec3> points;
    if (!alone) {
      points = read_points(folder + "/" + name.substr(0, name.find(".shape")) + ".pts");
    } else if (scene != nullptr && scene->program != nullptr) {
      points = make_points(scene->field()->bounds, 10000);
    }
    if (scene == nullptr || scene->program == nullptr || points.empty()) {
      std::printf("{\"name\": \"%s\", \"ok\": false}\n", name.c_str());
      continue;
    }
    fg::eval::EvalOptions quick;
    quick.within_mm = 1e-3;
    if (!warm) {  // starting the GPU is not part of any job
      gpu->evaluate(scene, points, quick)->wait();
      warm = true;
    }
    // A scene that is opened again is new to the GPU.
    std::array<double, 3> preparing{};
    bool used = true;
    for (double& t : preparing) {
      open();
      const auto job = gpu->evaluate(scene, points, quick);
      job->wait();
      t = job->gpu().preparing;
      used = used && job->gpu().used;
    }
    std::sort(preparing.begin(), preparing.end());

    std::vector<fg::eval::Sample> slow;
    std::vector<fg::eval::Sample> fast;
    const auto ask = [&](const auto& engine, const fg::eval::EvalOptions& options, auto& out) {
      const auto job = engine->evaluate(scene, points, options);
      job->wait();
      out.assign(job->samples().begin(), job->samples().end());
    };
    const double cpu_asking = middle_of_three([&] { ask(cpu, {}, slow); });
    const double gpu_asking = middle_of_three([&] { ask(gpu, quick, fast); });
    std::size_t triangles = 0;
    double tolerance = 0.0;
    const auto draw = [&](const auto& engine) {
      const auto job = engine->surface(scene);
      if (job->wait() != JobState::Succeeded) return;
      triangles = job->surface().triangles.size() / 3;
      tolerance = job->surface().tolerance;
    };
    const double cpu_drawing = alone ? 0.0 : once([&] { draw(cpu); });
    const double gpu_drawing = once([&] { draw(gpu); });

    // 100 times the points, for the GPU only: it is made for many.
    std::vector<fg::Vec3> many;
    for (int k = 0; k < 100; ++k) many.insert(many.end(), points.begin(), points.end());
    const double gpu_many = middle_of_three([&] { gpu->evaluate(scene, many, quick)->wait(); });
```
*… 22 more lines: [bench/engine_race.cpp:88-189](vscode://file/C:/Users/3agamawy/fieldgeom/bench/engine_race.cpp:88)*
<!-- context:end -->

## Connections
- [[dot-field()_1]] - `calls` [INFERRED]
- [[engine_race.cpp]] - `contains` [EXTRACTED]
- [[make_points()_1]] - `calls` [EXTRACTED]
- [[middle_of_three()]] - `calls` [EXTRACTED]
- [[once()]] - `calls` [EXTRACTED]
- [[processor()]] - `calls` [EXTRACTED]
- [[read_points()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_228