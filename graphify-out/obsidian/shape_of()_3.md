---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 378"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_378
---

# shape_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[document.cpp]] · [src/api/document.cpp:42](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:42)

```cpp
graph::Shape shape_of(const std::shared_ptr<const Scene>& scene) {
  if (scene == nullptr) return {};
  return graph::Shape{scene->graph, scene->root, scene->features};
}
```
<!-- context:end -->

## Connections
- [[Scene_28]] - `references` [EXTRACTED]
- [[Shape_22]] - `references` [EXTRACTED]
- [[document.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_42]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_378