---
source_file: "include/fieldgeom/process/stock.h"
type: "code"
community: "Community 376"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_376
---

# .probe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock::probe` · in [[stock.h]] · [include/fieldgeom/process/stock.h:85](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/stock.h:85)

```cpp
  // The stock at points that say their frame, on the given state. A point of another frame is
  // moved to machine zero, and what the move adds is in its error bound. Empty when the state
  // cannot be compiled or a frame does not exist.
  std::vector<StockSample> probe(std::span<const Placed> points, std::uint64_t state) const;
```
<!-- context:end -->

## Connections
- [[dot-probe()_1]] - `calls` [EXTRACTED]
- [[Placed_7]] - `references` [EXTRACTED]
- [[Stock]] - `method` [EXTRACTED]
- [[StockSample]] - `references` [EXTRACTED]
- [[span_38]] - `references` [EXTRACTED]
- [[vector_119]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_376