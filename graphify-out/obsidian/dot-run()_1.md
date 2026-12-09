---
source_file: "src/api/simulator.h"
type: "code"
community: "Community 150"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_150
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Simulator::run` · in [[simulator.h]] · [src/api/simulator.h:26](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.h:26)

```cpp
  // False with `why`: it cannot be done. False without: it was cancelled.
  bool run(const Simulation& ask, unsigned threads, JobContext& job, SimulationResult& out,
           std::string& why);
```

Defined at [src/api/simulator.cpp:172](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.cpp:172):

```cpp
bool Simulator::run(const Simulation& ask, unsigned threads, JobContext& job, SimulationResult& out,
                    std::string& why) {
  const std::lock_guard<std::mutex> lock(mutex_);
  why.clear();
  lost_ = false;
  const bool good = simulate(ask, threads, job, out, why);
  if (lost_) {  // a card that failed once is of no use
    cards_.clear();
    solids_.clear();
    standing_.clear();
    motions_ = nullptr;
  }
  return good;
}
```
<!-- context:end -->

## Connections
- [[dot-simulate()_1]] - `calls` [INFERRED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Simulation]] - `references` [EXTRACTED]
- [[SimulationResult]] - `references` [EXTRACTED]
- [[Simulator]] - `method` [EXTRACTED]
- [[simulator.cpp]] - `contains` [EXTRACTED]
- [[string_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_150