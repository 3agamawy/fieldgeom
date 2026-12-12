---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 57"
location: "L298"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# sizes_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:298](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:298)

```cpp
// The sizes of the shape as the design states them, each with the parameter that holds it.
void sizes_json(const api::Scene& scene, const graph::Node& node, JsonWriter& w) {
  w.key("shape").begin_object();
  w.key("kind").text(graph::kind_name(node.kind));
  w.key("sizes").begin_array();
  const std::span<const std::string_view> names = size_names(node.kind);
  for (std::size_t i = 0; i < names.size() && i < node.args.size(); ++i) {
    w.begin_object(true);
    w.key("what").text(names[i]);
    if (const graph::ParamId* id = std::get_if<graph::ParamId>(&node.args[i])) {
      const graph::Param* p = scene.graph.find_param(*id);
      if (p != nullptr) {
        w.key("value").exact(p->value);
        w.key("param").text(p->name);
      }
    } else {
      w.key("value").exact(std::get<double>(node.args[i]));
    }
    w.end_object();
  }
  w.end_array();
  // A scale above the shape: a length of the model is a stated length times this.
  if (scene.program != nullptr) {
    for (const compile::Leaf& leaf : scene.program->leaves) {
      if (leaf.source.v != node.id.v) continue;
      const double scale = leaf.place.stretch.mid();
      if (scale != 1.0) w.key("scale").exact(scale);
      break;
    }
  }
  w.end_object();
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [INFERRED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[Node_20]] - `references` [EXTRACTED]
- [[Scene_36]] - `references` [EXTRACTED]
- [[design_face_json()]] - `calls` [EXTRACTED]
- [[face.cpp]] - `contains` [EXTRACTED]
- [[size_names()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57