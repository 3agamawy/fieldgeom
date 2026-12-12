---
source_file: "include/fieldgeom/process/stock.h"
type: "code"
community: "Community 376"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_376
---

# StockSample

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::StockSample` · in [[stock.h]] · [include/fieldgeom/process/stock.h:51](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/stock.h:51)

```cpp
struct StockSample {
  eval::Sample sample;
  std::uint64_t state = 0;  // the state of the stock the answer was made on
  Claim claim = Claim::CannotSay;
};
```
<!-- context:end -->

## Connections
- [[dot-probe()_1]] - `references` [EXTRACTED]
- [[Claim]] - `references` [EXTRACTED]
- [[Sample_34]] - `references` [EXTRACTED]
- [[Stockprobe()]] - `references` [EXTRACTED]
- [[claim_1]] - `defines` [EXTRACTED]
- [[sample_35]] - `defines` [EXTRACTED]
- [[state_15]] - `defines` [EXTRACTED]
- [[stock.h]] - `contains` [EXTRACTED]
- [[uint64_t_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_376