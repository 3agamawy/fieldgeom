---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 194"
location: "L412"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_194
---

# SimulateJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SimulateJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:412](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:412)

```cpp
// ----------------------------------------------------------------------------- simulate
struct SimulateJob::Impl final : Job::Core {
  Simulation simulation;
  SimulationResult result;
  unsigned threads = 1;
  std::shared_ptr<Simulator> simulator;

  JobState run() {
    SimulationResult out;
    if (!simulator->run(simulation, threads, *this, out, failure)) {
      return failure.empty() ? JobState::Cancelled : JobState::Failed;
    }
    result = std::move(out);
    return JobState::Succeeded;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-run()_10]] - `method` [EXTRACTED]
- [[Core_1]] - `inherits` [EXTRACTED]
- [[Simulation]] - `references` [EXTRACTED]
- [[SimulationResult]] - `references` [EXTRACTED]
- [[Simulator_2]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[result_2]] - `defines` [EXTRACTED]
- [[shared_ptr_28]] - `references` [EXTRACTED]
- [[simulation_1]] - `defines` [EXTRACTED]
- [[simulator_3]] - `defines` [EXTRACTED]
- [[threads_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_194