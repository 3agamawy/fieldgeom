---
source_file: "include/fieldgeom/sweep/sweep.h"
type: "code"
community: "Community 14"
location: "L102"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_14
---

# .id()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::Swept::id` · in [[sweep.h]] · [include/fieldgeom/sweep/sweep.h:102](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/sweep/sweep.h:102)

```cpp
  const Box3& bounds() const { return bounds_; }                  // contains the whole swept solid
  const std::array<std::uint8_t, 32>& id() const { return id_; }  // a hash of tool and moves
```
<!-- context:end -->

## Connections
- [[dot-sweep()]] - `calls` [INFERRED]
- [[Stockparts()]] - `calls` [INFERRED]
- [[Swept]] - `method` [EXTRACTED]
- [[array_4]] - `references` [EXTRACTED]
- [[uint8_t_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_14