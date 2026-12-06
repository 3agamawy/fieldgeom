---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Fixture Shell Emission"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# EngineConfig

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::EngineConfig` · in [[engine.h]] · [include/fieldgeom/api/engine.h:33](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:33)

```cpp
struct EngineConfig {
  // Threads a batch of points is split over. No result depends on this number. The backend, the
  // memory limit and the seed arrive with their phases.
  unsigned threads = 1;
};
```
<!-- context:end -->

## Connections
- [[dot-Engine()]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[Enginecreate()]] - `references` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[threads]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission