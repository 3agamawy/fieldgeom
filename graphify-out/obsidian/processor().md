---
source_file: "bench/engine_race.cpp"
type: "code"
community: "Community 228"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_228
---

# processor()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine_race.cpp]] · [bench/engine_race.cpp:76](vscode://file/C:/Users/3agamawy/fieldgeom/bench/engine_race.cpp:76)

```cpp
// One thread works out the faces of a design, all threads answer distances to a solid.
int processor(unsigned threads, const std::string& design, const std::string& solid) {
  fg::api::EngineConfig config;
  config.threads = threads;
  const auto engine = fg::api::Engine::create(config);
  const double one = middle_of_three([&] { engine->load_file(design)->wait(); });
  const auto load = engine->load_file(solid);
  load->wait();
  if (load->scene() == nullptr || load->scene()->program == nullptr) return 1;
  const auto points = make_points(load->scene()->program->bounds, 50000);
  const double all = middle_of_three([&] { engine->evaluate(load->scene(), points)->wait(); });
  std::printf("{\"one\": %.6g, \"all\": %.6g}\n", one, all);
  return 0;
}
```
<!-- context:end -->

## Connections
- [[engine_race.cpp]] - `contains` [EXTRACTED]
- [[main()_5]] - `calls` [EXTRACTED]
- [[make_points()_1]] - `calls` [EXTRACTED]
- [[middle_of_three()]] - `calls` [EXTRACTED]
- [[string_61]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_228