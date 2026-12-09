---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 236"
location: "L545"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_236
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
- [[Engine_7]] - `references` [EXTRACTED]
- [[Scene_14]] - `references` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[engine_8]] - `defines` [EXTRACTED]
- [[load()]] - `references` [EXTRACTED]
- [[load_path()]] - `references` [EXTRACTED]
- [[scene_15]] - `defines` [EXTRACTED]
- [[shared_ptr_21]] - `references` [EXTRACTED]
- [[unique_ptr_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_236