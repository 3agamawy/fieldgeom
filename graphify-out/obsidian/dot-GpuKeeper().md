---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 142"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_142
---

# .GpuKeeper()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuKeeper::GpuKeeper` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:126](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:126)

```cpp
  explicit GpuKeeper(std::uint64_t memory = 0) : budget_(std::make_shared<CardBudget>(memory)) {}
```
<!-- context:end -->

## Connections
- [[GpuKeeper]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_142