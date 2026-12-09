---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 249"
location: "L537"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# Engine::evaluate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::evaluate` · in [[engine.cpp]] · [src/api/engine.cpp:537](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:537)

```cpp
std::unique_ptr<EvalJob> Engine::evaluate(std::shared_ptr<const Scene> scene,
                                          std::vector<Vec3> points,
                                          const eval::EvalOptions& options) {
  auto impl = std::make_unique<EvalJob::Impl>();
  EvalJob::Impl* job = impl.get();
  job->scene = std::move(scene);
  job->points = std::move(points);
  job->options = options;
  job->threads = config_.threads;
  job->keeper = keeper_;
  job->start("evaluation", [job] { return job->run(); });
  return std::unique_ptr<EvalJob>(new EvalJob(std::move(impl)));
}
```
<!-- context:end -->

## Connections
- [[Engine_1]] - `method` [EXTRACTED]
- [[EvalJob]] - `references` [EXTRACTED]
- [[EvalOptions]] - `references` [EXTRACTED]
- [[Scene_19]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_25]] - `references` [EXTRACTED]
- [[unique_ptr_11]] - `references` [EXTRACTED]
- [[vector_60]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249