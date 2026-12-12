---
source_file: "include/fieldgeom/process/stock.h"
type: "code"
community: "Community 123"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_123
---

# to_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stock.h]] · [include/fieldgeom/process/stock.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/stock.h:41)

```cpp
constexpr const char* to_string(Claim c) {
  return c == Claim::Exact ? "exact" : c == Claim::AtLeast ? "at least" : "cannot say";
}
```
<!-- context:end -->

## Connections
- [[Claim]] - `references` [EXTRACTED]
- [[stock.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_123