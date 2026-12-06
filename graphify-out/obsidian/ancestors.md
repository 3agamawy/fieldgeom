---
source_file: "src/step/schema.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# ancestors

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[schema.h]] · [src/step/schema.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.h:56)

```cpp
  std::array<std::uint64_t, (kEntCount + 63) / 64> ancestors{};  // bit set, itself included
```
<!-- context:end -->

## Connections
- [[EntityInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan