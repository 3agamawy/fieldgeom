---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 183"
location: "L256"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_183
---

# changed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:256](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:256)

```cpp
std::shared_ptr<const Scene> changed(const Scene& scene, std::span<const NewSize> sizes,
                                     std::string& why) {
  if (scene.faces == nullptr) {
    why = "only a design has parameters";
    return nullptr;
  }
  graph::Shape shape{scene.graph, scene.root, scene.features};
  std::vector<graph::Command> commands;
  for (const NewSize& size : sizes) {
    const graph::Param* param = nullptr;
    for (const graph::Param& p : shape.graph.params()) {
      if (p.name != size.name) continue;
      if (param != nullptr) {
        why = "the design has more than one parameter \"" + size.name + "\"";
        return nullptr;
      }
      param = &p;
    }
    if (param == nullptr) {
      why = "the design has no parameter \"" + size.name + "\"";
      return nullptr;
    }
    commands.push_back(graph::SetParam{param->id, size.value});
  }
  Diagnostics found;
  const auto said = [&found, &why](const char* otherwise) {
    why = found.items().empty() ? otherwise : found.items()[0].message;
  };
  if (!graph::apply(shape, commands, found)) {
    said("the change was refused");
    return nullptr;
  }
  compile::Compiled compiled = compile::compile(shape.graph, shape.root);
  if (compiled.program == nullptr) {
    for (Diagnostic& d : compiled.diagnostics) found.add(std::move(d));
    said("the changed design has no field");
    return nullptr;
  }
  auto out = std::make_shared<Scene>();
  out->import.file = scene.import.file;
  out->graph = std::move(shape.graph);
  out->root = shape.root;
  out->features = std::move(shape.features);
  for (Diagnostic& d : compiled.diagnostics) out->diagnostics.add(std::move(d));
  out->program = std::move(compiled.program);
  out->faces = std::make_shared<const DesignFaces>(out->program, scene.faces->threads(),
                                                   scene.faces->memory());
  return out;
}
```
<!-- context:end -->

## Connections
- [[26. Warm re-evaluation in place when a parameter changes]] - `references` [INFERRED]
- [[dot-items()]] - `calls` [INFERRED]
- [[dot-memory()_2]] - `calls` [INFERRED]
- [[dot-params()]] - `calls` [INFERRED]
- [[dot-threads()]] - `calls` [INFERRED]
- [[Diagnostics]] - `references` [INFERRED]
- [[Documentset()]] - `calls` [INFERRED]
- [[NewSize]] - `references` [EXTRACTED]
- [[Scene_14]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [INFERRED]
- [[make_version()]] - `calls` [INFERRED]
- [[scene.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_20]] - `references` [EXTRACTED]
- [[span_13]] - `references` [EXTRACTED]
- [[string_44]] - `references` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_183