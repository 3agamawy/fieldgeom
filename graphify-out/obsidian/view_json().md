---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 215"
location: "L256"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_215
---

# view_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:256](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:256)

```cpp
std::string view_json(const api::Scene& scene) {
  const io::ModelExtent extent = io::measure(scene.import);
  const bool design = scene.import.file.format == "fieldgeom shape";
  cli::ViewStats stats;
  const std::string out = "{\"report\":" + io::report_json(scene.import, extent) +
                          ",\"outline\":" + cli::view_model_json(scene.import, extent, stats);
  JsonWriter w;
  w.begin_object();
  w.key("solid").flag(scene.program != nullptr);
  w.key("design").flag(design);
  if (scene.program != nullptr && std::isfinite(norm(scene.program->bounds.hi)) &&
      std::isfinite(norm(scene.program->bounds.lo))) {
    w.key("box").begin_array();
    put(w, scene.program->bounds.lo);
    put(w, scene.program->bounds.hi);
    w.end_array();
  }
  if (design && scene.program != nullptr) {
    const graph::Fingerprint print = graph::fingerprint(scene.graph, scene.root);
    w.key("fingerprint").begin_object();
    w.key("code").text(print.code);
    w.key("complete").flag(print.complete);
    w.key("missing").text(print.missing);
    w.key("equation").text(print.formula);
    w.end_object();
  }
  w.key("diagnostics").begin_array();
  for (const Diagnostic& d : scene.diagnostics.items()) {
    w.begin_object();
    w.key("severity").text(to_string(d.severity));
    w.key("code").text(d.code);
    w.key("id").count(d.entity_id);
    w.key("message").text(d.message);
    w.key("effect").text(d.effect);
    w.end_object();
  }
  w.end_array();
  w.end_object();
  return out + ",\"field\":" + w.take() + "}";
}
```
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[dot-view()_2]] - `calls` [EXTRACTED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Scene_17]] - `references` [EXTRACTED]
- [[put()]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[string_64]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_215