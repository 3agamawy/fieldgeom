---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 150"
location: "L227"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_150
---

# shape_scene()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:227](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:227)

```cpp
std::shared_ptr<const Scene> shape_scene(std::string_view text, std::string name, JobContext& job) {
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
  if (job.cancelled()) return nullptr;
  job.report("working out the faces", 0.6);
  boundary::Table table = boundary::build(*scene->program);
  scene->exact = std::move(table.program);
  if (scene->exact == nullptr) {
    scene->diagnostics.add(Severity::Info, "scene.no_faces", {}, 0,
                           "the faces of the design were not worked out: " + table.why,
                           "near edges a distance can be too small, and is then marked as a bound");
  }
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
- [[Scene_17]] - `references` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_8]] - `references` [EXTRACTED]
- [[string_80]] - `references` [EXTRACTED]
- [[string_view_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_150