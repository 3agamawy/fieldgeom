---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 88"
location: "L843"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# Engine::witnesses()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::witnesses` · in [[engine.cpp]] · [src/api/engine.cpp:843](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:843)

```cpp
std::unique_ptr<WitnessJob> Engine::witnesses(std::shared_ptr<const Scene> scene,
                                              WitnessRequest request) {
  auto impl = std::make_unique<WitnessJob::Impl>();
  WitnessJob::Impl* job = impl.get();
  job->scene = std::move(scene);
  job->request = std::move(request);
  job->threads = config_.threads;
  job->keeper = keeper_;
  job->start("witness cache", [job] { return job->run(); });
  return std::unique_ptr<WitnessJob>(new WitnessJob(std::move(impl)));
}
```
<!-- context:end -->

## Connections
- [[Engine_1]] - `method` [EXTRACTED]
- [[Scene_40]] - `references` [EXTRACTED]
- [[WitnessJob]] - `references` [EXTRACTED]
- [[WitnessRequest]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_57]] - `references` [EXTRACTED]
- [[unique_ptr_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88