---
source_file: "src/api/scene.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L247"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# resources()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:247](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:247)

```cpp
compile::Resources resources(const Scene& scene) {
  auto sets = std::make_shared<std::map<Digest, std::shared_ptr<const brep::FaceSet>>>();
  for (const SceneSolid& solid : scene.solids) sets->emplace(solid.set->info().id, solid.set);
  return [sets](const graph::ResourceId& id) {
    const auto found = sets->find(id.hash);
    return found == sets->end() ? std::shared_ptr<const brep::FaceSet>() : found->second;
  };
}
```
<!-- context:end -->

## Connections
- [[dot-run()_3]] - `calls` [EXTRACTED]
- [[Scene_10]] - `references` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data