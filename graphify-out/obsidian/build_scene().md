---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 183"
location: "L222"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_183
---

# build_scene()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:222](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:222)

```cpp
std::shared_ptr<const Scene> build_scene(io::ImportResult import, JobContext& job,
                                         const brep::FaceSetOptions& options) {
  auto scene = std::make_shared<Scene>();
  scene->import = std::move(import);
  Builder builder(*scene, job, options);
  if (!builder.run()) return nullptr;
  return scene;
}
```
<!-- context:end -->

## Connections
- [[Engineload()]] - `calls` [INFERRED]
- [[FaceSetOptions]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Scene_11]] - `references` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_183