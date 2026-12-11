---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Community 130"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_130
---

# name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:111](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:111)

```cpp
Named name(const api::Scene& scene, const eval::Sample& s) {
  Named out;
  out.owner =
      graph::owner_of(scene.features, scene.graph, {graph::NodeId{s.patch.node()}, s.patch.face()});
  out.feature = scene.features.find(out.owner.feature);
  out.info = api::describe(scene, s.patch);
  if (!out.info.known) {
    out.node = scene.graph.find(graph::NodeId{s.patch.node()});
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
- [[dot-face()_5]] - `calls` [INFERRED]
- [[dot-node()_1]] - `calls` [INFERRED]
- [[Features]] - `references` [INFERRED]
- [[Graph]] - `references` [INFERRED]
- [[Named]] - `references` [EXTRACTED]
- [[Sample_7]] - `references` [EXTRACTED]
- [[Scene_4]] - `references` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[sample_json()]] - `calls` [EXTRACTED]
- [[write_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_130