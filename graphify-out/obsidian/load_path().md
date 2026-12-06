---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L519"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# load_path()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:519](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:519)

```cpp
Loaded load_path(const std::string& path, unsigned threads = 3) {
  Loaded out;
  fg::api::EngineConfig config;
  config.threads = threads;
  out.engine = fg::api::Engine::create(config);
  const auto job = out.engine->load_file(path);
  EXPECT_EQ(job->wait(), fg::api::JobState::Succeeded) << job->failure();
  out.scene = job->scene();
  return out;
}
```
<!-- context:end -->

## Connections
- [[Loaded_1]] - `references` [EXTRACTED]
- [[TEST()_3]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[load()]] - `calls` [EXTRACTED]
- [[scene_3]] - `calls` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan