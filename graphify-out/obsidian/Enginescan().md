---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 88"
location: "L855"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# Engine::scan()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::scan` · in [[engine.cpp]] · [src/api/engine.cpp:855](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:855)

```cpp
std::unique_ptr<ScanJob> Engine::scan(std::shared_ptr<const Scene> scene, ScanRequest request) {
  auto impl = std::make_unique<ScanJob::Impl>();
  ScanJob::Impl* job = impl.get();
  job->scene = std::move(scene);
  job->request = std::move(request);
  job->threads = config_.threads;
  job->keeper = keeper_;
  job->start("comparison with the scan", [job] { return job->run(); });
  return std::unique_ptr<ScanJob>(new ScanJob(std::move(impl)));
}
```
<!-- context:end -->

## Connections
- [[Engine_1]] - `method` [EXTRACTED]
- [[ScanJob]] - `references` [EXTRACTED]
- [[ScanRequest]] - `references` [EXTRACTED]
- [[Scene_40]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_57]] - `references` [EXTRACTED]
- [[unique_ptr_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88