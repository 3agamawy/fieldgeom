---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 378"
location: "L13"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_378
---

# edited()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[document.cpp]] · [src/api/document.cpp:13](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:13)

```cpp
std::shared_ptr<const Scene> edited(const Scene& scene, const graph::Shape& shape,
                                    std::string& why) {
  // The placements the model has keep their numbers, so a face the edit does not touch keeps
  // its record in every placement.
  std::span<const compile::InstanceInfo> placements;
  if (scene.program != nullptr) placements = scene.program->instances;
  compile::Compiled compiled =
      compile::compile(shape.graph, shape.root, resources(scene), placements);
  if (compiled.program == nullptr) {
    why = compiled.diagnostics.empty() ? "the edited part has no field"
                                       : compiled.diagnostics.front().message;
    return nullptr;
  }
  auto out = std::make_shared<Scene>();
  out->import = scene.import;  // the file as it was read. An edit never changes it
  out->graph = shape.graph;
  out->root = shape.root;
  out->features = shape.features;
  out->components = scene.components;
  out->solids = scene.solids;  // the same prepared solids: nothing is prepared again
  out->occurrences = scene.occurrences;
  out->diagnostics = scene.diagnostics;
  for (Diagnostic& d : compiled.diagnostics) out->diagnostics.add(std::move(d));
  out->program = std::move(compiled.program);
  return out;
}
```
<!-- context:end -->

## Connections
- [[Documentedit()]] - `calls` [EXTRACTED]
- [[Scene_28]] - `references` [EXTRACTED]
- [[Shape_22]] - `references` [EXTRACTED]
- [[document.cpp]] - `contains` [EXTRACTED]
- [[resources_1]] - `calls` [INFERRED]
- [[shared_ptr_42]] - `references` [EXTRACTED]
- [[string_102]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_378