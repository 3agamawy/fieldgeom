---
source_file: "include/fieldgeom/process/stock.h"
type: "code"
community: "Community 460"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_460
---

# CannotSay

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stock.h]] · [include/fieldgeom/process/stock.h:47](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/stock.h:47)

```cpp
// The answer to "is the distance above (below) this limit": Yes and No only where the bound of
// the value proves it.
enum class Answer : std::uint8_t { Yes, No, CannotSay };
```
<!-- context:end -->

## Connections
- [[Answer_4]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_460