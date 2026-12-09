---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 357"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_357
---

# gpu_memory

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.h]] · [include/fieldgeom/api/engine.h:47](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:47)

```cpp
  // For tests: the bytes the card may use for the bricks of a scene. 0: what it has free, less a
  // margin. What does not fit is taken a part of the space at a time (GpuUse::groups).
  std::uint64_t gpu_memory = 0;
```
<!-- context:end -->

## Connections
- [[EngineConfig]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_357