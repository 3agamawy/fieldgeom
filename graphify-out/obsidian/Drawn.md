---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 46"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_46
---

# Drawn

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:32)

```cpp
struct Drawn {
  std::unique_ptr<fg::api::Engine> engine;
  std::shared_ptr<const fg::api::Scene> scene;
  Surface surface;
};
```
<!-- context:end -->

## Connections
- [[Engine_10]] - `references` [EXTRACTED]
- [[Scene_22]] - `references` [EXTRACTED]
- [[Surface_23]] - `references` [EXTRACTED]
- [[draw()_2]] - `references` [EXTRACTED]
- [[engine_11]] - `defines` [EXTRACTED]
- [[farthest_drawn_point()]] - `references` [EXTRACTED]
- [[farthest_true_point()]] - `references` [EXTRACTED]
- [[mesh_test.cpp]] - `contains` [EXTRACTED]
- [[scene_23]] - `defines` [EXTRACTED]
- [[shared_ptr_30]] - `references` [EXTRACTED]
- [[surface_24]] - `defines` [EXTRACTED]
- [[unique_ptr_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_46