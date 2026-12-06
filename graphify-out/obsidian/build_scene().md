---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 19"
location: "L216"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_19
---

# build_scene()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:216](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:216)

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
- [[Scene_7]] - `references` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_7]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_19