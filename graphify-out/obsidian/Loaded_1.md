---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 187"
location: "L545"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_187
---

# Loaded

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:545](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:545)

```cpp
struct Loaded {
  std::unique_ptr<fg::api::Engine> engine;
  std::shared_ptr<const fg::api::Scene> scene;
};
```
<!-- context:end -->

## Connections
- [[Engine_6]] - `references` [EXTRACTED]
- [[Scene_11]] - `references` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[engine_7]] - `defines` [EXTRACTED]
- [[load()_1]] - `references` [EXTRACTED]
- [[load_path()]] - `references` [EXTRACTED]
- [[scene_12]] - `defines` [EXTRACTED]
- [[shared_ptr_13]] - `references` [EXTRACTED]
- [[unique_ptr_7]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_187