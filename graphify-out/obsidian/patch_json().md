---
source_file: "apps/fg/view_slices.cpp"
type: "code"
community: "Community 144"
location: "L157"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_144
---

# patch_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_slices.cpp]] · [apps/fg/view_slices.cpp:157](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_slices.cpp:157)

```cpp
void patch_json(const api::Scene& scene, const eval::PatchId& p, JsonWriter& j) {
  const api::PatchInfo info = api::describe(scene, p);
  if (!info.known) {
    // Not an imported solid: a primitive of the graph, named by its node.
    const graph::Node* node = scene.graph.find(graph::NodeId{p.node()});
    if (node == nullptr) {
      j.null();
      return;
    }
    j.begin_object(true);
    j.key("node").count(node->id.v);
    j.key("kind").text(graph::kind_name(node->kind));
    j.key("name").text(node->name);
    j.key("face").count(p.face());
    // The side as a person calls it, and the node that puts it there.
    const bool primitive = static_cast<int>(node->kind) < prim::kShapeCount;
    j.key("side").text(
        primitive ? std::string(prim::face_name(static_cast<prim::Shape>(node->kind), p.face()))
                  : "face " + std::to_string(p.face()));
    std::string path;
    if (p.instance() < scene.program->instances.size()) {
      for (const graph::NodeId id : scene.program->instances[p.instance()].path) {
        const graph::Node* placing = scene.graph.find(id);
        if (placing == nullptr) continue;
        path += (path.empty() ? "" : " / ") +
                (placing->name.empty() ? "node " + std::to_string(id.v) : placing->name);
      }
    }
    j.key("path").text(path);
    j.end_object();
    return;
  }
  const io::Part& part = scene.import.parts[info.part];
  j.begin_object(true);
  j.key("part").text(part.name);
  j.key("part_index").count(info.part);
  j.key("path").text(api::path_text(scene, info));
  if (info.has_face) {
    const brep::Face& face = part.model.faces[info.face];
    j.key("face").count(info.face);
    j.key("id").count(face.source.entity_id);
    j.key("type").text(face.source.entity_type);
    j.key("surface").text(face.surface < part.model.surfaces.size()
                              ? brep::to_string(part.model.surfaces[face.surface].kind)
                              : "");
  }
  j.end_object();
}
```
<!-- context:end -->

## Connections
- [[dot-face()_5]] - `calls` [INFERRED]
- [[dot-instance()]] - `calls` [INFERRED]
- [[dot-node()_1]] - `calls` [INFERRED]
- [[Graph]] - `references` [INFERRED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Scene_7]] - `references` [EXTRACTED]
- [[view_slices.cpp]] - `contains` [EXTRACTED]
- [[view_slices_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_144