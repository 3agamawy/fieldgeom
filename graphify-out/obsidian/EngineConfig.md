---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 342"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_342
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
  // For tests: the bytes the card may use for the bricks of a scene. 0: what it has free, less a
  // margin. What does not fit is taken a part of the space at a time (GpuUse::groups).
  std::uint64_t gpu_memory = 0;
};
```
<!-- context:end -->

## Connections
- [[Engine_1]] - `references` [EXTRACTED]
- [[EngineEngine()]] - `references` [EXTRACTED]
- [[Enginecreate()]] - `references` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[gpu_1]] - `defines` [EXTRACTED]
- [[gpu_memory]] - `defines` [EXTRACTED]
- [[threads_6]] - `defines` [EXTRACTED]
- [[uint64_t_30]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_342