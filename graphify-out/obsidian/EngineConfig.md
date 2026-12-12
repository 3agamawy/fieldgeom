---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 241"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_241
---

# EngineConfig

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::EngineConfig` · in [[engine.h]] · [include/fieldgeom/api/engine.h:43](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:43)

```cpp
struct EngineConfig {
  // Threads a batch of points is split over. No result depends on this number. The memory limit
  // and the seed arrive with their phases.
  unsigned threads = 1;
  // Surfaces are drawn with the graphics card, and it answers points that may be a little off
  // (EvalOptions::within_mm). Without a card, or for a field it cannot take, the processor does it.
  bool gpu = false;
  // The bytes the bricks of all scenes together may take (Engine::memory()). 0: learnt at the
  // start, the least of what the card has free and what this process may still take (the limit of
  // the job object it runs in, else the memory that is free), each less a margin. A scene takes at
  // most what is left less a quarter of the whole, which stays for smaller files, or all that is
  // left once no more than that quarter is. What does not fit is taken a part of the space at a
  // time (GpuUse::groups), or left to the processor (GpuUse::needed).
  std::uint64_t gpu_memory = 0;
  // Which solids of a loaded file are searched for a surface that passes through itself
  // (face_set.crossing): every solid, or only those with freeform faces, the way before.
  brep::OverlapCheck overlap_check = brep::OverlapCheck::All;
};
```
<!-- context:end -->

## Connections
- [[Engine_1]] - `references` [EXTRACTED]
- [[EngineEngine()]] - `references` [EXTRACTED]
- [[Enginecreate()]] - `references` [EXTRACTED]
- [[OverlapCheck]] - `references` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[gpu]] - `defines` [EXTRACTED]
- [[gpu_memory]] - `defines` [EXTRACTED]
- [[overlap_check_1]] - `defines` [EXTRACTED]
- [[threads_2]] - `defines` [EXTRACTED]
- [[uint64_t_31]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_241