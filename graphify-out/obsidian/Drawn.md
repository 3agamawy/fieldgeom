---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 46"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_46
---

# Drawn

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:34](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:34)

```cpp
struct Drawn {
  std::unique_ptr<fg::api::Engine> engine;
  std::shared_ptr<const fg::api::Scene> scene;
  Surface surface;
};
```
<!-- context:end -->

## Connections
- [[Engine_14]] - `references` [EXTRACTED]
- [[Scene_32]] - `references` [EXTRACTED]
- [[Surface_25]] - `references` [EXTRACTED]
- [[draw()_2]] - `references` [EXTRACTED]
- [[engine_15]] - `defines` [EXTRACTED]
- [[farthest_drawn_point()]] - `references` [EXTRACTED]
- [[farthest_true_point()]] - `references` [EXTRACTED]
- [[mesh_test.cpp]] - `contains` [EXTRACTED]
- [[scene_33]] - `defines` [EXTRACTED]
- [[shared_ptr_43]] - `references` [EXTRACTED]
- [[surface_26]] - `defines` [EXTRACTED]
- [[unique_ptr_20]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_46