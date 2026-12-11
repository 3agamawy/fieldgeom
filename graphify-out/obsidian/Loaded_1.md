---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 236"
location: "L577"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_236
---

# Loaded

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:577](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:577)

```cpp
struct Loaded {
  std::unique_ptr<fg::api::Engine> engine;
  std::shared_ptr<const fg::api::Scene> scene;
};
```
<!-- context:end -->

## Connections
- [[Engine_9]] - `references` [EXTRACTED]
- [[Scene_15]] - `references` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[engine_10]] - `defines` [EXTRACTED]
- [[load()]] - `references` [EXTRACTED]
- [[load_path()]] - `references` [EXTRACTED]
- [[scene_16]] - `defines` [EXTRACTED]
- [[shared_ptr_21]] - `references` [EXTRACTED]
- [[unique_ptr_8]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_236