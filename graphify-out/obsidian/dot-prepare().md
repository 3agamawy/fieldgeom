---
source_file: "src/api/simulator.h"
type: "code"
community: "Community 137"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_137
---

# .prepare()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Simulator::prepare` · [src/api/simulator.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.h:50)

```cpp
  bool prepare(const std::vector<Stands>& all, unsigned threads, JobContext& job,
               SimulationResult& out, std::string& why);
```
<!-- context:end -->

## Connections
- [[dot-cancelled()]] - `calls` [INFERRED]
- [[dot-lose()]] - `calls` [INFERRED]
- [[dot-report()]] - `calls` [INFERRED]
- [[dot-run()_4]] - `calls` [INFERRED]
- [[dot-simulate()_1]] - `calls` [INFERRED]
- [[JobContext]] - `references` [EXTRACTED]
- [[SimulationResult]] - `references` [EXTRACTED]
- [[Simulator]] - `method` [EXTRACTED]
- [[Stands]] - `references` [EXTRACTED]
- [[simulator.cpp]] - `contains` [EXTRACTED]
- [[string_15]] - `references` [EXTRACTED]
- [[vector_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_137