---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 109"
location: "L374"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SimulateJob::Impl::run` · in [[engine.cpp]] · [src/api/engine.cpp:374](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:374)

```cpp
  JobState run() {
    SimulationResult out;
    if (!simulator->run(simulation, threads, *this, out, failure)) {
      return failure.empty() ? JobState::Cancelled : JobState::Failed;
    }
    result = std::move(out);
    return JobState::Succeeded;
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_10]] - `calls` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]
- [[SimulateJobImpl]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109