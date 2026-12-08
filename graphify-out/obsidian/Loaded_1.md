---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 190"
location: "L544"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# Loaded

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:544](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:544)

```cpp
struct Loaded {
  std::unique_ptr<fg::api::Engine> engine;
  std::shared_ptr<const fg::api::Scene> scene;
};
```
<!-- context:end -->

## Connections
- [[Engine_3]] - `references` [EXTRACTED]
- [[Scene_9]] - `references` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[engine_4]] - `defines` [EXTRACTED]
- [[load()]] - `references` [EXTRACTED]
- [[load_path()]] - `references` [EXTRACTED]
- [[scene_10]] - `defines` [EXTRACTED]
- [[shared_ptr_13]] - `references` [EXTRACTED]
- [[unique_ptr_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190