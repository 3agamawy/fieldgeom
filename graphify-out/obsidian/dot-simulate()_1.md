---
source_file: "src/api/simulator.h"
type: "code"
community: "Community 137"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_137
---

# .simulate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Simulator::simulate` · [src/api/simulator.h:46](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.h:46)

```cpp
  bool simulate(const Simulation& ask, unsigned threads, JobContext& job, SimulationResult& out,
                std::string& why);
```
<!-- context:end -->

## Connections
- [[dot-cancelled()]] - `calls` [INFERRED]
- [[dot-lose()]] - `calls` [INFERRED]
- [[dot-place()]] - `calls` [INFERRED]
- [[dot-prepare()]] - `calls` [INFERRED]
- [[dot-report()]] - `calls` [INFERRED]
- [[dot-run()_1]] - `calls` [INFERRED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Simulation]] - `references` [EXTRACTED]
- [[SimulationResult]] - `references` [EXTRACTED]
- [[Simulator]] - `method` [EXTRACTED]
- [[make_version()]] - `calls` [EXTRACTED]
- [[simulator.cpp]] - `contains` [EXTRACTED]
- [[since()_3]] - `calls` [EXTRACTED]
- [[string_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_137