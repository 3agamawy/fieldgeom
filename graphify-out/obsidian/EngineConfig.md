---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 88"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# EngineConfig

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::EngineConfig` · in [[engine.h]] · [include/fieldgeom/api/engine.h:38](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:38)

```cpp
struct EngineConfig {
  // Threads a batch of points is split over. No result depends on this number. The memory limit
  // and the seed arrive with their phases.
  unsigned threads = 1;
  // Surfaces are drawn with the graphics card, and it answers points that may be a little off
  // (EvalOptions::within_mm). Without a card, or for a field it cannot take, the processor does it.
  bool gpu = false;
};
```
<!-- context:end -->

## Connections
- [[Engine_1]] - `references` [EXTRACTED]
- [[EngineEngine()]] - `references` [EXTRACTED]
- [[Enginecreate()]] - `references` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[gpu_1]] - `defines` [EXTRACTED]
- [[threads_6]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88