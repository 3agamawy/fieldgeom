---
source_file: "tests/far_from_origin_test.cpp"
type: "code"
community: "Community 67"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# placed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[far_from_origin_test.cpp]] · [tests/far_from_origin_test.cpp:101](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:101)

```cpp
// An import under one Transform.
ScenePtr placed(const fg::api::Scene& scene) {
  auto moved = std::make_shared<fg::api::Scene>(scene);
  moved->root = moved->graph.add(fg::graph::Kind::Transform, {scene.root}, {kFar, kFar, kFar});
  moved->program =
      fg::compile::compile(moved->graph, moved->root, fg::api::resources(scene)).program;
  return moved;
}
```
<!-- context:end -->

## Connections
- [[Scene_36]] - `references` [EXTRACTED]
- [[ScenePtr_2]] - `references` [EXTRACTED]
- [[TEST()_45]] - `calls` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67