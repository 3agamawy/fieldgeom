---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 279"
location: "L224"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# loaded()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:224](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:224)

```cpp
ScenePtr loaded(fg::api::Engine& engine, const std::string& name, const Graph& g, NodeId root) {
  fg::graph::Shape shape;
  shape.graph = g;
  shape.root = root;
  const auto job = engine.load(
      std::make_unique<fg::io::MemorySource>(name + ".shape.json", fg::graph::to_json(shape)));
  return job->wait() == fg::api::JobState::Succeeded ? job->scene() : nullptr;
}
```
<!-- context:end -->

## Connections
- [[Engine_11]] - `references` [EXTRACTED]
- [[Engine_1]] - `references` [INFERRED]
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[ScenePtr_1]] - `references` [EXTRACTED]
- [[TEST()_21]] - `calls` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]
- [[string_78]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279