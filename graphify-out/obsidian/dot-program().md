---
source_file: "include/fieldgeom/process/stock.h"
type: "code"
community: "Community 146"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_146
---

# .program()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock::program` · in [[stock.h]] · [include/fieldgeom/process/stock.h:77](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/stock.h:77)

```cpp
  // The stock as it was after `state` moves, in the coordinates of machine zero. Without a
  // program, and with diagnostics, when it cannot be compiled or the state does not exist.
  compile::Compiled program(std::uint64_t state) const;
```
<!-- context:end -->

## Connections
- [[dot-program()]] - `calls` [EXTRACTED]
- [[Compiled]] - `references` [EXTRACTED]
- [[Stock]] - `method` [EXTRACTED]
- [[Stockfield()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_146