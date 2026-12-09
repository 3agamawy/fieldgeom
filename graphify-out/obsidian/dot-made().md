---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 124"
location: "L68"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_124
---

# .made()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignBricks::made` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:68](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:68)

```cpp
  std::shared_ptr<GpuEvaluator> made() const;  // null: not yet
```

Defined at [src/api/gpu_evaluator.cpp:414](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:414):

```cpp
std::shared_ptr<GpuEvaluator> DesignBricks::made() const {
  const std::lock_guard<std::mutex> lock(mutex_);
  return made_;
}
```
<!-- context:end -->

## Connections
- [[dot-eval()]] - `calls` [INFERRED]
- [[DesignBricks]] - `method` [EXTRACTED]
- [[GpuEvaluator]] - `references` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_124