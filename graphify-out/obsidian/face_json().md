---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 57"
location: "L441"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# face_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:441](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:441)

```cpp
bool face_json(const api::Scene& scene, const eval::PatchId& patch, JsonWriter& w) {
  const api::PatchInfo info = api::describe(scene, patch);
  if (!info.known || !info.has_face) return false;
  const io::Part& part = scene.import.parts[info.part];
  const brep::Model& m = part.model;
  const brep::Face& face = m.faces[info.face];
  const ToModel to = to_model(scene, patch);
  w.begin_object();
  w.key("id").count(face.source.entity_id);
  w.key("name").text(face.name);
  w.key("part").text(part.name);
  w.key("path").text(api::path_text(scene, info));
  w.key("placed").flag(!to.identity);  // its numbers were moved from the part's own frame
  w.key("provenance");
  api::patch_json(patch, w);
  surface_json(m, face, to, w);
  std::set<std::uint32_t> mine;
  w.key("edges").begin_array();
  for (const brep::Loop& loop : face.loops) {
    for (const brep::CoEdge& ce : loop.coedges) {
      if (ce.edge >= m.edges.size() || !mine.insert(ce.edge).second) continue;
      edge_json(m, m.edges[ce.edge], to, w);
    }
  }
  w.end_array();
  // The faces that share an edge with it, in the order of the file.
  w.key("neighbours").begin_array();
  for (std::size_t f = 0; f < m.faces.size(); ++f) {
    if (f == info.face) continue;
    bool shares = false;
    for (const brep::Loop& loop : m.faces[f].loops) {
      for (const brep::CoEdge& ce : loop.coedges) shares = shares || mine.contains(ce.edge);
    }
    if (!shares) continue;
    const brep::Face& other = m.faces[f];
    w.begin_object(true);
    w.key("id").count(other.source.entity_id);
    w.key("surface").text(other.surface < m.surfaces.size()
                              ? brep::to_string(m.surfaces[other.surface].kind)
                              : "unknown");
    w.end_object();
  }
  w.end_array();
  w.end_object();
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-face()_6]] - `calls` [INFERRED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Scene_23]] - `references` [EXTRACTED]
- [[edge_json()]] - `calls` [EXTRACTED]
- [[face.cpp]] - `contains` [EXTRACTED]
- [[surface_json()]] - `calls` [EXTRACTED]
- [[to_model()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57