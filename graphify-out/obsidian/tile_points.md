---
source_file: "include/fieldgeom/eval/budget.h"
type: "code"
community: "Community 263"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# tile_points

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[budget.h]] · [include/fieldgeom/eval/budget.h:57](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/budget.h:57)

```cpp
  std::vector<Missing> missing;   // by point: why it has no answer, or Nothing
  std::uint64_t needed = 0;       // bytes the fast evaluator would take for all points at once
  std::uint64_t tile_points = 0;  // the points of one tile. 0: the fast evaluator was not used
```
<!-- context:end -->

## Connections
- [[Budgeted]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263