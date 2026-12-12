---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L600"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# bricks_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:600](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:600)

```cpp
// The bytes the bricks of a test part take on the card, with no limit. 0: there is no card.
std::uint64_t bricks_of(const std::string& name) {
  fg::api::EngineConfig with;
  with.gpu = true;
  const auto engine = fg::api::Engine::create(with);
  const auto load = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/step/" + name);
  if (load->wait() != fg::api::JobState::Succeeded) return 0;
  fg::eval::EvalOptions quick;
  quick.within_mm = 1e-3;
  const auto job = engine->evaluate(load->scene(), {{0.0, 0.0, 0.0}}, quick);
  job->wait();
  return job->gpu().used ? job->gpu().memory : 0;
}
```
<!-- context:end -->

## Connections
- [[dot-configure()_1]] - `calls` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]
- [[string_113]] - `references` [EXTRACTED]
- [[uint64_t_57]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43