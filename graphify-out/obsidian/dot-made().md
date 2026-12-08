---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 259"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_259
---

# .made()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignBricks::made` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:62](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:62)

```cpp
  std::shared_ptr<GpuEvaluator> made() const;  // null: not yet
```

Defined at [src/api/gpu_evaluator.cpp:172](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:172):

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

#graphify/code #graphify/EXTRACTED #community/Community_259