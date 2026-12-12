---
source_file: "include/fieldgeom/process/stock.h"
type: "code"
community: "Community 146"
location: "L92"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_146
---

# .move_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock::move_of` · in [[stock.h]] · [include/fieldgeom/process/stock.h:92](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/stock.h:92)

```cpp
  // Which move, counted from 1 over all cuts in the order they were made, the surface of this
  // record was cut by, on the given state. 0 for a record that is no cut surface.
  std::uint64_t move_of(PatchId record, std::uint64_t state) const;
```
<!-- context:end -->

## Connections
- [[Stock]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_146