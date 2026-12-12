---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 88"
location: "L866"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# Engine::dfm()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::dfm` · in [[engine.cpp]] · [src/api/engine.cpp:866](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:866)

```cpp
std::unique_ptr<DfmJob> Engine::dfm(std::shared_ptr<const Scene> scene, DfmRequest request) {
  auto impl = std::make_unique<DfmJob::Impl>();
  DfmJob::Impl* job = impl.get();
  job->scene = std::move(scene);
  job->request = std::move(request);
  job->threads = config_.threads;
  job->start("check", [job] { return job->run(); });
  return std::unique_ptr<DfmJob>(new DfmJob(std::move(impl)));
}
```
<!-- context:end -->

## Connections
- [[DfmJob]] - `references` [EXTRACTED]
- [[DfmRequest_3]] - `references` [EXTRACTED]
- [[Engine_1]] - `method` [EXTRACTED]
- [[Scene_40]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_52]] - `references` [EXTRACTED]
- [[unique_ptr_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88