---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 187"
location: "L549"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_187
---

# load_path()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:549](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:549)

```cpp
Loaded load_path(const std::string& path, unsigned threads = 3, bool gpu = false) {
  Loaded out;
  fg::api::EngineConfig config;
  config.threads = threads;
  config.gpu = gpu;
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
- [[TEST()_4]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[load()_1]] - `calls` [EXTRACTED]
- [[scene_12]] - `calls` [EXTRACTED]
- [[string_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_187