---
source_file: "tests/cli_test.cpp"
type: "code"
community: "CLI Tests"
location: "L344"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/CLI_Tests
---

# load()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:344](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:344)

```cpp
Loaded load(const std::string& file, unsigned threads = 3) {
  Loaded out;
  fg::api::EngineConfig config;
  config.threads = threads;
  out.engine = fg::api::Engine::create(config);
  const auto job = out.engine->load_file(data(file));
  EXPECT_EQ(job->wait(), fg::api::JobState::Succeeded) << job->failure();
  out.scene = job->scene();
  return out;
}
```
<!-- context:end -->

## Connections
- [[Loaded_1]] - `references` [EXTRACTED]
- [[TEST()_11]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[data()]] - `calls` [EXTRACTED]
- [[scene_8]] - `calls` [EXTRACTED]
- [[string_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/CLI_Tests