---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Community 123"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_123
---

# name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:99](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:99)

```cpp
Named name(const api::Scene& scene, const eval::Sample& s) {
  Named out;
  out.info = api::describe(scene, s.patch);
  if (!out.info.known) {
    out.node = scene.graph.find(graph::NodeId{s.patch.node});
    return out;
  }
  out.part = &scene.import.parts[out.info.part];
  out.occurrence = api::path_text(scene, out.info);
  if (out.info.has_face) {
    out.face = &out.part->model.faces[out.info.face];
    if (out.face->surface < out.part->model.surfaces.size()) {
      out.surface = brep::to_string(out.part->model.surfaces[out.face->surface].kind);
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [INFERRED]
- [[Named]] - `references` [EXTRACTED]
- [[Sample_5]] - `references` [EXTRACTED]
- [[Scene_5]] - `references` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[write_json()]] - `calls` [EXTRACTED]
- [[write_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_123