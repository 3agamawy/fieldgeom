---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 76"
location: "L515"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_76
---

# Loaded

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:515](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:515)

```cpp
struct Loaded {
  std::unique_ptr<fg::api::Engine> engine;
  std::shared_ptr<const fg::api::Scene> scene;
};
```
<!-- context:end -->

## Connections
- [[Engine]] - `references` [EXTRACTED]
- [[Scene_12]] - `references` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[engine_1]] - `defines` [EXTRACTED]
- [[load()_1]] - `references` [EXTRACTED]
- [[load_path()]] - `references` [EXTRACTED]
- [[scene_13]] - `defines` [EXTRACTED]
- [[shared_ptr_13]] - `references` [EXTRACTED]
- [[unique_ptr_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_76