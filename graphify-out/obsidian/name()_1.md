---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Expected Shell Data"
location: "L103"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:103](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:103)

```cpp
Named name(const api::Scene& scene, const eval::Sample& s) {
  Named out;
  out.owner =
      graph::owner_of(scene.features, scene.graph, {graph::NodeId{s.patch.node}, s.patch.face});
  out.feature = scene.features.find(out.owner.feature);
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
- [[Features]] - `references` [INFERRED]
- [[Graph]] - `references` [INFERRED]
- [[Named]] - `references` [EXTRACTED]
- [[Sample_10]] - `references` [EXTRACTED]
- [[Scene_12]] - `references` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[write_json()_1]] - `calls` [EXTRACTED]
- [[write_text()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data