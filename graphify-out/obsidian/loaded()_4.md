---
source_file: "tests/far_from_origin_test.cpp"
type: "code"
community: "Community 67"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# loaded()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[far_from_origin_test.cpp]] · [tests/far_from_origin_test.cpp:94](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:94)

```cpp
ScenePtr loaded(fg::api::Engine& engine, std::string name, std::string bytes) {
  const auto job =
      engine.load(std::make_unique<fg::io::MemorySource>(std::move(name), std::move(bytes)));
  return job->wait() == fg::api::JobState::Succeeded ? job->scene() : nullptr;
}
```
<!-- context:end -->

## Connections
- [[Engine_17]] - `references` [EXTRACTED]
- [[Engine_1]] - `references` [INFERRED]
- [[ScenePtr_3]] - `references` [EXTRACTED]
- [[TEST()_49]] - `calls` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `contains` [EXTRACTED]
- [[string_134]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67