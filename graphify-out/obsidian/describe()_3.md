---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 77"
location: "L359"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_77
---

# describe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:359](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:359)

```cpp
PatchInfo describe(const Scene& scene, const eval::PatchId& patch) {
  PatchInfo out;
  // Nodes are numbered in the order they were made, so both tables are sorted by node.
  const auto solid =
      std::lower_bound(scene.solids.begin(), scene.solids.end(), patch.node(),
                       [](const SceneSolid& s, std::uint64_t node) { return s.node.v < node; });
  if (solid == scene.solids.end() || solid->node.v != patch.node()) return out;
  if (scene.program == nullptr || patch.instance() >= scene.program->instances.size()) return out;
  for (const NodeId above : scene.program->instances[patch.instance()].path) {
    const auto o =
        std::lower_bound(scene.occurrences.begin(), scene.occurrences.end(), above,
                         [](const SceneOccurrence& a, NodeId node) { return a.node < node; });
    if (o == scene.occurrences.end() || o->node != above) return PatchInfo{};
    out.path.push_back(static_cast<std::uint32_t>(o - scene.occurrences.begin()));
  }
  out.known = true;
  out.part = solid->part;
  out.solid = solid->solid;
  out.face = patch.face();
  out.has_face = patch.face() < scene.import.parts[out.part].model.faces.size();
  out.root = kNoComponent;
  if (!out.path.empty()) {
    out.root = scene.occurrences[out.path[0]].parent;
  } else {
    const io::Assembly& assembly = scene.import.assembly;
    for (const std::uint32_t r : assembly.roots) {
      if (r < assembly.components.size() &&
          assembly.components[r].part == static_cast<std::int32_t>(out.part)) {
        out.root = r;
        break;
      }
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-face()_5]] - `calls` [INFERRED]
- [[dot-instance()]] - `calls` [INFERRED]
- [[dot-node()_1]] - `calls` [INFERRED]
- [[PatchId]] - `references` [EXTRACTED]
- [[PatchInfo]] - `references` [EXTRACTED]
- [[Scene_38]] - `references` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_77