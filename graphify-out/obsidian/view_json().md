---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L493"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# view_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:493](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:493)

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
  // The loosest seams of the file, loosest first (plans/VIEWER_FIXES.md, item 5): the edge, the
  // faces that meet there, and the gap. Each as the file numbers it.
  struct Loose {
    std::size_t part;
    const brep::Seam* seam;
  };
  std::vector<Loose> loose;
  for (std::size_t p = 0; p < scene.import.parts.size(); ++p) {
    for (const brep::SolidCheck& solid : scene.import.parts[p].check.solids) {
      for (const brep::Seam& seam : solid.loosest) loose.push_back({p, &seam});
    }
  }
  std::stable_sort(loose.begin(), loose.end(),
                   [](const Loose& a, const Loose& b) { return a.seam->gap > b.seam->gap; });
  loose.resize(std::min(loose.size(), brep::kLoosestSeams));
  w.key("seams").begin_array();
  for (const Loose& l : loose) {
    const brep::Model& model = scene.import.parts[l.part].model;
    w.begin_object(true);
    w.key("part").count(l.part);
    w.key("edge").count(model.edges[l.seam->edge].source.entity_id);
    w.key("faces").begin_array(true);
    for (const std::uint32_t f : l.seam->faces) {
      if (f < model.faces.size()) w.count(model.faces[f].source.entity_id);
    }
    w.end_array();
    w.key("gap").number(l.seam->gap);
    w.end_object();
  }
  w.end_array();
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
- [[dot-fingerprint()]] - `calls` [EXTRACTED]
- [[dot-items()]] - `calls` [INFERRED]
- [[dot-view()_3]] - `calls` [EXTRACTED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Scene_4]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[put()_1]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122