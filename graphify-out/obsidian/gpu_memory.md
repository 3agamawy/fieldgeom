---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 241"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_241
---

# gpu_memory

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.h]] · [include/fieldgeom/api/engine.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:56)

```cpp
  // The bytes the bricks of all scenes together may take (Engine::memory()). 0: learnt at the
  // start, the least of what the card has free and what this process may still take (the limit of
  // the job object it runs in, else the memory that is free), each less a margin. A scene takes at
  // most what is left less a quarter of the whole, which stays for smaller files, or all that is
  // left once no more than that quarter is. What does not fit is taken a part of the space at a
  // time (GpuUse::groups), or left to the processor (GpuUse::needed).
  std::uint64_t gpu_memory = 0;
```
<!-- context:end -->

## Connections
- [[EngineConfig]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_241