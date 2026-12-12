---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 401"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_401
---

# ClearanceOptions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::dfm::ClearanceOptions` · in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:56)

```cpp
struct ClearanceOptions {
  double tolerance = 0.01;         // mm: how narrow the interval is to become
  std::uint64_t most = 2'000'000;  // boxes looked at in one round. More: it stops and says so
};
```
<!-- context:end -->

## Connections
- [[DfmRequest]] - `references` [EXTRACTED]
- [[clearance()]] - `references` [EXTRACTED]
- [[dfm.h]] - `contains` [EXTRACTED]
- [[most_3]] - `defines` [EXTRACTED]
- [[tolerance_9]] - `defines` [EXTRACTED]
- [[uint64_t_51]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_401