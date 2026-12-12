---
source_file: "include/fieldgeom/eval/budget.h"
type: "code"
community: "Community 201"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_201
---

# recheck

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[budget.h]] · [include/fieldgeom/eval/budget.h:31](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/budget.h:31)

```cpp
  // Of every tile the fast evaluator answered, this many points are asked of the reference as
  // well. A pair of one status that is farther apart than its bounds allow is a fault. 0: no
  // such check.
  std::uint32_t recheck = 0;
```
<!-- context:end -->

## Connections
- [[Limits]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_201