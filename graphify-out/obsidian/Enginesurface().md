---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 249"
location: "L551"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# Engine::surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::surface` · in [[engine.cpp]] · [src/api/engine.cpp:551](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:551)

```cpp
std::unique_ptr<SurfaceJob> Engine::surface(std::shared_ptr<const Scene> scene,
                                            const mesh::SurfaceOptions& options) {
  auto impl = std::make_unique<SurfaceJob::Impl>();
  SurfaceJob::Impl* job = impl.get();
  job->scene = std::move(scene);
  job->options = options;
  job->threads = config_.threads;
  job->keeper = keeper_;
  job->start("surface", [job] { return job->run(); });
  return std::unique_ptr<SurfaceJob>(new SurfaceJob(std::move(impl)));
}
```
<!-- context:end -->

## Connections
- [[Engine_1]] - `method` [EXTRACTED]
- [[Scene_19]] - `references` [EXTRACTED]
- [[SurfaceJob]] - `references` [EXTRACTED]
- [[SurfaceOptions]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_25]] - `references` [EXTRACTED]
- [[unique_ptr_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249