---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 57"
location: "L349"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# design_face_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:349](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:349)

```cpp
bool design_face_json(const api::Scene& scene, const eval::PatchId& patch, JsonWriter& w) {
  if (patch.role() != SurfaceRole::PrimitiveFace) return false;
  graph::NodeId id;
  id.v = static_cast<decltype(id.v)>(patch.node());
  const graph::Node* node = scene.graph.find(id);
  if (node == nullptr || !basic(node->kind)) return false;
  w.begin_object();
  w.key("node").count(node->id.v);
  w.key("kind").text(graph::kind_name(node->kind));
  w.key("name").text(node->name);
  w.key("face").count(patch.face());
  w.key("side").text(side_name(node, patch.face()));
  w.key("placed").flag(false);  // the numbers below are in the model's frame as they stand
  w.key("provenance");
  api::patch_json(patch, w);
  sizes_json(scene, *node, w);
  feature_json(scene, patch, w);

  // The face as it is on the finished part, from the faces that were worked out for the design
  // (fieldgeom/boundary/table.h). A design that has none (one with an offset) gives its sizes only.
  const std::shared_ptr<const compile::Program> made =
      scene.faces != nullptr ? scene.faces->get() : nullptr;
  const std::shared_ptr<const brep::Model> model =
      scene.faces != nullptr ? scene.faces->model() : nullptr;
  const std::vector<compile::FaceFrom>* from = nullptr;
  if (made != nullptr && model != nullptr) {
    for (const compile::Leaf& leaf : made->leaves) {
      if (leaf.from != nullptr && leaf.from->size() == model->faces.size()) from = leaf.from.get();
    }
  }
  const auto is_mine = [&](const compile::FaceFrom& o) {
    return o.source.v == patch.node() && o.face == patch.face() && o.instance == patch.instance();
  };
  std::vector<std::uint32_t> mine;
  if (from != nullptr) {
    for (std::uint32_t f = 0; f < from->size(); ++f) {
      if (is_mine((*from)[f])) mine.push_back(f);
    }
  }
  if (mine.empty()) {
    w.end_object();
    return true;
  }
  const brep::Model& m = *model;
  const ToModel to;
  surface_json(m, m.faces[mine.front()], to, w);
  // An edge that two pieces of this face share lies inside the face: it is no edge of the part.
  std::map<std::uint32_t, int> uses;
  for (const std::uint32_t f : mine) {
    for (const brep::Loop& loop : m.faces[f].loops) {
      for (const brep::CoEdge& ce : loop.coedges) {
        if (ce.edge < m.edges.size()) ++uses[ce.edge];
      }
    }
  }
  const auto borders = [&](std::uint32_t edge) {
    const auto found = uses.find(edge);
    return found != uses.end() && found->second == 1;
  };
  w.key("edges").begin_array();
  for (const auto& [edge, count] : uses) {
    if (count == 1) edge_json(m, m.edges[edge], to, w);
  }
  w.end_array();
  // The faces of other shapes that share an edge with it, each once.
  std::set<std::pair<std::uint64_t, std::uint32_t>> seen;
  w.key("neighbours").begin_array();
  for (std::uint32_t f = 0; f < m.faces.size(); ++f) {
    const compile::FaceFrom& o = (*from)[f];
    if (is_mine(o)) continue;
    bool shares = false;
    for (const brep::Loop& loop : m.faces[f].loops) {
      for (const brep::CoEdge& ce : loop.coedges) shares = shares || borders(ce.edge);
    }
    if (!shares || !seen.insert({o.source.v, o.face}).second) continue;
    const graph::Node* other = scene.graph.find(o.source);
    const brep::Face& face = m.faces[f];
    w.begin_object(true);
    w.key("node").count(o.source.v);
    w.key("name").text(other != nullptr ? other->name : "");
```
*… 11 more lines: [apps/service/face.cpp:349-439](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:349)*
<!-- context:end -->

## Connections
- [[dot-face()_5]] - `calls` [INFERRED]
- [[dot-face()_6]] - `calls` [INFERRED]
- [[dot-instance()]] - `calls` [INFERRED]
- [[dot-node()_1]] - `calls` [INFERRED]
- [[dot-role()_1]] - `calls` [INFERRED]
- [[After the eleven the sizes of a design under a click (2026-12-11)]] - `references` [INFERRED]
- [[DesignFaces]] - `references` [INFERRED]
- [[Graph]] - `references` [INFERRED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Scene_23]] - `references` [EXTRACTED]
- [[basic()]] - `calls` [EXTRACTED]
- [[edge_json()]] - `calls` [EXTRACTED]
- [[face.cpp]] - `contains` [EXTRACTED]
- [[feature_json()]] - `calls` [EXTRACTED]
- [[side_name()]] - `calls` [EXTRACTED]
- [[sizes_json()]] - `calls` [EXTRACTED]
- [[surface_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57