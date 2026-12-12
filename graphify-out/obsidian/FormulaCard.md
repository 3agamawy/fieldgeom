---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 142"
location: "L117"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_142
---

# FormulaCard

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::FormulaCard` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:117](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:117)

```cpp
// The card with the formula of one design at a time, for every evaluator that uses one.
struct FormulaCard {
  std::mutex mutex;
  std::shared_ptr<gpu::BrickEngine> engine;
  std::uint64_t next = 1;
  std::uint64_t loaded = 0;  // whose formula is there
};
```
<!-- context:end -->

## Connections
- [[dot-create()_1]] - `references` [EXTRACTED]
- [[BrickEngine]] - `references` [EXTRACTED]
- [[FormulaEvaluator]] - `references` [EXTRACTED]
- [[GpuKeeper]] - `references` [EXTRACTED]
- [[engine_6]] - `defines` [EXTRACTED]
- [[gpu_evaluator.h]] - `contains` [EXTRACTED]
- [[loaded_2]] - `defines` [EXTRACTED]
- [[mutex_12]] - `defines` [EXTRACTED]
- [[mutex_1]] - `references` [EXTRACTED]
- [[next_1]] - `defines` [EXTRACTED]
- [[shared_ptr_15]] - `references` [EXTRACTED]
- [[uint64_t_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_142