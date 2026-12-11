---
source_file: "tests/field_apart_test.cpp"
type: "code"
community: "Community 105"
location: "L114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_105
---

# loaded()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[field_apart_test.cpp]] · [tests/field_apart_test.cpp:114](vscode://file/C:/Users/3agamawy/fieldgeom/tests/field_apart_test.cpp:114)

```cpp
ScenePtr loaded(fg::api::Engine& engine, const std::string& name, const Design& d) {
  fg::graph::Shape shape;
  shape.graph = d.g;
  shape.root = d.root;
  const auto job = engine.load(
      std::make_unique<fg::io::MemorySource>(name + ".shape.json", fg::graph::to_json(shape)));
  return job->wait() == fg::api::JobState::Succeeded ? job->scene() : nullptr;
}
```
<!-- context:end -->

## Connections
- [[Design]] - `references` [EXTRACTED]
- [[Engine_3]] - `references` [EXTRACTED]
- [[Engine_1]] - `references` [INFERRED]
- [[ScenePtr]] - `references` [EXTRACTED]
- [[TEST()_1]] - `calls` [EXTRACTED]
- [[field_apart_test.cpp]] - `contains` [EXTRACTED]
- [[string_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_105