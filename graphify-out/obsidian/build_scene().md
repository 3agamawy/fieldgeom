---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 290"
location: "L221"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_290
---

# build_scene()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:221](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:221)

```cpp
std::shared_ptr<const Scene> build_scene(io::ImportResult import, JobContext& job) {
  auto scene = std::make_shared<Scene>();
  scene->import = std::move(import);
  Builder builder(*scene, job);
  if (!builder.run()) return nullptr;
  return scene;
}
```
<!-- context:end -->

## Connections
- [[Engineload()]] - `calls` [INFERRED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Scene_27]] - `references` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_290