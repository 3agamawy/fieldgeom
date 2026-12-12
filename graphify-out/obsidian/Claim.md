---
source_file: "include/fieldgeom/process/stock.h"
type: "code"
community: "Community 123"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_123
---

# Claim

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Claim` · in [[stock.h]] · [include/fieldgeom/process/stock.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/stock.h:34)

```cpp
// What an answer says about the true signed distance d at its point.
enum class Claim : std::uint8_t {
  Exact,      // d is within error_bound of value
  AtLeast,    // the point is on the side the sign of value says, at least |value| - error_bound
              // from the surface. It may be farther
  CannotSay,  // nothing
};
```
<!-- context:end -->

## Connections
- [[AtLeast]] - `case_of` [EXTRACTED]
- [[CannotSay]] - `case_of` [EXTRACTED]
- [[Exact_4]] - `case_of` [EXTRACTED]
- [[StockSample]] - `references` [EXTRACTED]
- [[claim_of()]] - `references` [EXTRACTED]
- [[stock.h]] - `contains` [EXTRACTED]
- [[to_string()_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_123