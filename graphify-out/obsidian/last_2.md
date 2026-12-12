---
source_file: "include/fieldgeom/query/query.h"
type: "code"
community: "Community 391"
location: "L89"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_391
---

# last

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[query.h]] · [include/fieldgeom/query/query.h:89](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/query/query.h:89)

```cpp
  std::uint64_t boxes = 0;  // boxes looked at
  std::uint64_t cuts[3] = {0, 0, 0};  // how often a box was halved along x, y and z
  Box3 last;                          // the last box looked at
```
<!-- context:end -->

## Connections
- [[Highest]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_391