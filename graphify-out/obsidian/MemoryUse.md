---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 449"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_449
---

# MemoryUse

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::MemoryUse` · in [[engine.h]] · [include/fieldgeom/api/engine.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:63)

```cpp
// The memory the engine gives to the bricks of the open scenes on the card.
struct MemoryUse {
  std::uint64_t allowed = 0;  // bytes, for all scenes together
  std::uint64_t used = 0;     // what their bricks take now
  std::string from;           // where `allowed` came from
};
```
<!-- context:end -->

## Connections
- [[allowed]] - `defines` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[from_12]] - `defines` [EXTRACTED]
- [[string_120]] - `references` [EXTRACTED]
- [[uint64_t_61]] - `references` [EXTRACTED]
- [[used_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_449