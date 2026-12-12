---
source_file: "include/fieldgeom/eval/budget.h"
type: "code"
community: "Community 263"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# peak

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[budget.h]] · [include/fieldgeom/eval/budget.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/budget.h:59)

```cpp
  std::uint64_t tile_points = 0;  // the points of one tile. 0: the fast evaluator was not used
  std::uint64_t tiles = 0;        // tiles the fast evaluator answered
  std::uint64_t peak = 0;         // bytes of the largest of them
```
<!-- context:end -->

## Connections
- [[Budgeted]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263