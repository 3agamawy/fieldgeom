---
source_file: "include/fieldgeom/process/stock.h"
type: "code"
community: "Community 57"
location: "L113"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# .parts()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock::parts` · in [[stock.h]] · [include/fieldgeom/process/stock.h:113](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/stock.h:113)

```cpp
  // The cuts of a state: whole ones, and the last one as far as it had come. `sweeps` leaves
  // out a cut that is the same tool along the same moves as an earlier one: those are the
  // sweeps of the state's program, in its order.
  std::vector<Cut> parts(std::uint64_t state, bool sweeps) const;
```
<!-- context:end -->

## Connections
- [[Stock]] - `method` [EXTRACTED]
- [[Stockmove_of()]] - `calls` [EXTRACTED]
- [[Stockprogram()]] - `calls` [EXTRACTED]
- [[Stockzone_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57