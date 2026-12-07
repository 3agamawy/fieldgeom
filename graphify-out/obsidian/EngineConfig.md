---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 88"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# EngineConfig

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::EngineConfig` · in [[engine.h]] · [include/fieldgeom/api/engine.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:34)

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
- [[Engine_1]] - `references` [EXTRACTED]
- [[Enginecreate()]] - `references` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[threads_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88