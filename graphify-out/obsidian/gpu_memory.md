---
source_file: "apps/service/service.h"
type: "code"
community: "Community 230"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_230
---

# gpu_memory

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.h]] · [apps/service/service.h:46](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:46)

```cpp
  // The bytes the bricks of all open files may take together. 0: learnt at the start
  // (api::EngineConfig::gpu_memory).
  std::uint64_t gpu_memory = 0;
```
<!-- context:end -->

## Connections
- [[Config]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_230