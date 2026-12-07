---
source_file: "tests/cli_test.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L514"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# Loaded

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:514](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:514)

```cpp
struct Loaded {
  std::unique_ptr<fg::api::Engine> engine;
  std::shared_ptr<const fg::api::Scene> scene;
};
```
<!-- context:end -->

## Connections
- [[Engine_1]] - `references` [EXTRACTED]
- [[Scene_4]] - `references` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[engine_2]] - `defines` [EXTRACTED]
- [[load()]] - `references` [EXTRACTED]
- [[load_path()]] - `references` [EXTRACTED]
- [[scene_5]] - `defines` [EXTRACTED]
- [[shared_ptr_5]] - `references` [EXTRACTED]
- [[unique_ptr_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types