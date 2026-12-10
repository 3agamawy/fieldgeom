---
source_file: "tests/scene_support.h"
type: "code"
community: "Community 330"
location: "L334"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_330
---

# random_scene()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene_support.h]] · [tests/scene_support.h:334](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:334)

```cpp
inline Scene random_scene(std::mt19937_64& rng, const SceneOptions& options = {}) {
  Scene s;
  s.root = random_tree(s.graph, rng, 2, options);
  return s;
}
```
<!-- context:end -->

## Connections
- [[Scene_1]] - `references` [EXTRACTED]
- [[TEST()_11]] - `calls` [INFERRED]
- [[mt19937_64_10]] - `references` [EXTRACTED]
- [[random_tree()]] - `calls` [EXTRACTED]
- [[scene_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_330