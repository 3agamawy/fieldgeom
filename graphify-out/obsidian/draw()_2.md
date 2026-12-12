---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 437"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_437
---

# draw()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:39)

```cpp
Drawn draw(const std::string& path, unsigned threads = std::thread::hardware_concurrency()) {
  Drawn out;
  fg::api::EngineConfig config;
  config.threads = threads;
  out.engine = fg::api::Engine::create(config);
  const auto load = out.engine->load_file(path);
  EXPECT_EQ(load->wait(), fg::api::JobState::Succeeded) << load->failure();
  out.scene = load->scene();
  const auto job = out.engine->surface(out.scene);
  EXPECT_EQ(job->wait(), fg::api::JobState::Succeeded) << job->failure();
  out.surface = job->surface();
  return out;
}
```
<!-- context:end -->

## Connections
- [[Drawn]] - `references` [EXTRACTED]
- [[TEST()_33]] - `calls` [EXTRACTED]
- [[mesh_test.cpp]] - `contains` [EXTRACTED]
- [[scene_34]] - `calls` [EXTRACTED]
- [[string_101]] - `references` [EXTRACTED]
- [[surface_22]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_437