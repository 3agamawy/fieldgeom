---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Parser Tests"
location: "L417"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Parser_Tests
---

# Loaded

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:417](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:417)

```cpp
struct Loaded {
  std::unique_ptr<fg::api::Engine> engine;
  std::shared_ptr<const fg::api::Scene> scene;
};
```
<!-- context:end -->

## Connections
- [[Engine]] - `references` [EXTRACTED]
- [[Scene_4]] - `references` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[engine_1]] - `defines` [EXTRACTED]
- [[load()]] - `references` [EXTRACTED]
- [[load_path()]] - `references` [EXTRACTED]
- [[scene_5]] - `defines` [EXTRACTED]
- [[shared_ptr_5]] - `references` [EXTRACTED]
- [[unique_ptr_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Parser_Tests