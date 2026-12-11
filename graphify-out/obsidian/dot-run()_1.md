---
source_file: "src/api/simulator.h"
type: "code"
community: "Community 309"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_309
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Simulator::run` · [src/api/simulator.h:26](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.h:26)

```cpp
  // False with `why`: it cannot be done. False without: it was cancelled.
  bool run(const Simulation& ask, unsigned threads, JobContext& job, SimulationResult& out,
           std::string& why);
```
<!-- context:end -->

## Connections
- [[dot-simulate()_1]] - `calls` [INFERRED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Simulation]] - `references` [EXTRACTED]
- [[SimulationResult]] - `references` [EXTRACTED]
- [[Simulator]] - `method` [EXTRACTED]
- [[simulator.cpp]] - `contains` [EXTRACTED]
- [[string_82]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_309