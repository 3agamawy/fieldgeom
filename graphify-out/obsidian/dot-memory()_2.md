---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 142"
location: "L131"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_142
---

# .memory()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuKeeper::memory` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:131](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:131)

```cpp
  MemoryUse memory() const { return budget_->use(); }
```
<!-- context:end -->

## Connections
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Enginememory()]] - `calls` [INFERRED]
- [[GpuKeeper]] - `method` [EXTRACTED]
- [[MemoryUse_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_142