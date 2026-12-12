---
source_file: "include/fieldgeom/eval/budget.h"
type: "code"
community: "Community 201"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_201
---

# Limits

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::eval::Limits` · in [[budget.h]] · [include/fieldgeom/eval/budget.h:25](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/budget.h:25)

```cpp
struct Limits {
  std::uint64_t memory = 0;  // bytes the fast evaluator may take at once. 0: no limit
  double seconds = 0.0;      // for the whole batch. 0: no limit
  // Of every tile the fast evaluator answered, this many points are asked of the reference as
  // well. A pair of one status that is farther apart than its bounds allow is a fault. 0: no
  // such check.
  std::uint32_t recheck = 0;
  // The reference answers this many points between two looks at the clock.
  std::uint32_t reference_tile = 1024;
};
```
<!-- context:end -->

## Connections
- [[budget.h]] - `contains` [EXTRACTED]
- [[compile.cpp]] - `imports` [EXTRACTED]
- [[evaluate_within()]] - `references` [EXTRACTED]
- [[graph.cpp]] - `imports` [EXTRACTED]
- [[memory_5]] - `defines` [EXTRACTED]
- [[query.cpp]] - `imports` [EXTRACTED]
- [[recheck]] - `defines` [EXTRACTED]
- [[reference_tile]] - `defines` [EXTRACTED]
- [[seconds_1]] - `defines` [EXTRACTED]
- [[sweep.cpp]] - `imports` [EXTRACTED]
- [[uint32_t_34]] - `references` [EXTRACTED]
- [[uint64_t_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_201