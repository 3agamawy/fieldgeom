---
source_file: "include/fieldgeom/eval/budget.h"
type: "code"
community: "Community 263"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# needed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[budget.h]] · [include/fieldgeom/eval/budget.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/budget.h:56)

```cpp
  std::vector<Origin> origin;     // by point: who answered it
  std::vector<Missing> missing;   // by point: why it has no answer, or Nothing
  std::uint64_t needed = 0;       // bytes the fast evaluator would take for all points at once
```
<!-- context:end -->

## Connections
- [[Budgeted]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263