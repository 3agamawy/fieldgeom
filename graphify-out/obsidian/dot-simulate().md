---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 212"
location: "L248"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_212
---

# .simulate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::simulate` · in [[engine.h]] · [include/fieldgeom/api/engine.h:248](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:248)

```cpp
  // Starts scoring simulated motions and returns at once. Jobs of one engine take turns, and what
  // stands around the part stays ready from one to the next. Processor and graphics card give the
  // same scores.
  std::unique_ptr<SimulateJob> simulate(Simulation simulation);
```
<!-- context:end -->

## Connections
- [[Engine_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_212