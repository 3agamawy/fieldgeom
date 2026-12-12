---
source_file: "tests/edit_test.cpp"
type: "code"
community: "Community 173"
location: "L434"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# shape_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit_test.cpp]] · [tests/edit_test.cpp:434](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:434)

```cpp
std::string shape_text(const fg::api::Scene& scene) {
  return fg::graph::to_json(fg::graph::Shape{scene.graph, scene.root, scene.features});
}
```
<!-- context:end -->

## Connections
- [[Scene_13]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[edit_test.cpp]] - `contains` [EXTRACTED]
- [[string_39]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173