---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 88"
location: "L831"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# Engine::view_direct()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::view_direct` · in [[engine.cpp]] · [src/api/engine.cpp:831](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:831)

```cpp
std::unique_ptr<DirectJob> Engine::view_direct(std::shared_ptr<const Scene> scene,
                                               DirectRequest request) {
  auto impl = std::make_unique<DirectJob::Impl>();
  DirectJob::Impl* job = impl.get();
  job->scene = std::move(scene);
  job->request = std::move(request);
  job->threads = config_.threads;
  job->keeper = keeper_;
  job->start("direct view", [job] { return job->run(); });
  return std::unique_ptr<DirectJob>(new DirectJob(std::move(impl)));
}
```
<!-- context:end -->

## Connections
- [[DirectJob]] - `references` [EXTRACTED]
- [[DirectRequest]] - `references` [EXTRACTED]
- [[Engine_1]] - `method` [EXTRACTED]
- [[Scene_40]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_52]] - `references` [EXTRACTED]
- [[unique_ptr_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88