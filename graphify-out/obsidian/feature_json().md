---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 57"
location: "L331"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# feature_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:331](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:331)

```cpp
// The feature that names this face, when one does.
void feature_json(const api::Scene& scene, const eval::PatchId& patch, JsonWriter& w) {
  for (const graph::Feature& f : scene.features.list) {
    for (const graph::FaceName& n : f.faces) {
      if (n.origin.node.v != patch.node() || n.origin.face != patch.face()) continue;
      w.key("feature").begin_object(true);
      w.key("name").text(f.name);
      w.key("kind").text(f.kind);
      w.key("role").text(n.role);
      w.key("number").count(n.number);
      w.key("note").text(f.note);
      w.end_object();
      return;
    }
  }
}
```
<!-- context:end -->

## Connections
- [[dot-face()_5]] - `calls` [INFERRED]
- [[dot-node()_1]] - `calls` [INFERRED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Scene_35]] - `references` [EXTRACTED]
- [[design_face_json()]] - `calls` [EXTRACTED]
- [[face.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57