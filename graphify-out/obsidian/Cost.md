---
source_file: "include/fieldgeom/eval/budget.h"
type: "code"
community: "Community 201"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_201
---

# Cost

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::eval::Cost` · in [[budget.h]] · [include/fieldgeom/eval/budget.h:38](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/budget.h:38)

```cpp
// What the fast evaluator needs: bytes whatever the number of points, and bytes for every point
// of a tile. Asked before anything is sent to it.
struct Cost {
  std::uint64_t fixed = 0;
  std::uint64_t per_point = 0;
};
```
<!-- context:end -->

## Connections
- [[budget.h]] - `contains` [EXTRACTED]
- [[evaluate_within()]] - `references` [EXTRACTED]
- [[fixed]] - `defines` [EXTRACTED]
- [[per_point]] - `defines` [EXTRACTED]
- [[uint64_t_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_201