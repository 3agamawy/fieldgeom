---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 309"
location: "L231"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_309
---

# shape_scene()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:231](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:231)

```cpp
std::shared_ptr<const Scene> shape_scene(std::string_view text, std::string name, JobContext& job,
                                         unsigned threads) {
  auto scene = std::make_shared<Scene>();
  scene->import.file.name = std::move(name);
  scene->import.file.format = "fieldgeom shape";
  scene->import.file.bytes = text.size();
  job.report("reading the shape", 0.0);
  graph::Shape shape;
  if (!graph::from_json(text, shape, scene->diagnostics)) {
    return scene;  // no field, and the diagnostics say why
  }
  scene->import.file.complete = true;
  scene->graph = std::move(shape.graph);
  scene->root = shape.root;
  scene->features = std::move(shape.features);
  if (job.cancelled()) return nullptr;
  job.report("compiling the field", 0.5);
  compile::Compiled compiled = compile::compile(scene->graph, scene->root);
  for (Diagnostic& d : compiled.diagnostics) scene->diagnostics.add(std::move(d));
  scene->program = std::move(compiled.program);
  if (scene->program == nullptr) return scene;
  scene->faces = std::make_shared<const DesignFaces>(scene->program, threads);
  return scene;
}
```
<!-- context:end -->

## Connections
- [[dot-cancelled()]] - `calls` [INFERRED]
- [[dot-report()]] - `calls` [INFERRED]
- [[Engineload()]] - `calls` [INFERRED]
- [[H9 a shape file that cannot be read loads as a scene without a field]] - `rationale_for` [INFERRED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Scene_16]] - `references` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_20]] - `references` [EXTRACTED]
- [[string_43]] - `references` [EXTRACTED]
- [[string_view_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_309