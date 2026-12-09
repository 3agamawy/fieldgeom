---
source_file: "tests/ray_test.cpp"
type: "code"
community: "Community 315"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_315
---

# load()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ray_test.cpp]] · [tests/ray_test.cpp:65](vscode://file/C:/Users/3agamawy/fieldgeom/tests/ray_test.cpp:65)

```cpp
std::shared_ptr<const fg::api::Scene> load(const std::string& file) {
  const auto engine = fg::api::Engine::create();
  const auto job = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/step/" + file);
  EXPECT_EQ(job->wait(), fg::api::JobState::Succeeded);
  return job->scene();
}
```
<!-- context:end -->

## Connections
- [[Scene_21]] - `references` [EXTRACTED]
- [[TEST()_18]] - `calls` [EXTRACTED]
- [[ray_test.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_22]] - `references` [EXTRACTED]
- [[string_70]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_315