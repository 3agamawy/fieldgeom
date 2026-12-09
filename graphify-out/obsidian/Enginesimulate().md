---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 249"
location: "L563"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# Engine::simulate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::simulate` · in [[engine.cpp]] · [src/api/engine.cpp:563](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:563)

```cpp
std::unique_ptr<SimulateJob> Engine::simulate(Simulation simulation) {
  auto impl = std::make_unique<SimulateJob::Impl>();
  SimulateJob::Impl* job = impl.get();
  job->simulation = std::move(simulation);
  job->threads = std::max(1U, config_.threads);
  job->simulator = simulator_;
  job->start("simulation", [job] { return job->run(); });
  return std::unique_ptr<SimulateJob>(new SimulateJob(std::move(impl)));
}
```
<!-- context:end -->

## Connections
- [[Engine_1]] - `method` [EXTRACTED]
- [[SimulateJob]] - `references` [EXTRACTED]
- [[Simulation]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249