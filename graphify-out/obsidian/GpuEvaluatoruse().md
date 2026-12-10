---
source_file: "src/api/gpu_evaluator.cpp"
type: "code"
community: "Community 275"
location: "L427"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_275
---

# GpuEvaluator::use()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuEvaluator::use` · in [[gpu_evaluator.cpp]] · [src/api/gpu_evaluator.cpp:427](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:427)

```cpp
GpuUse GpuEvaluator::use() const {
  const std::lock_guard<std::mutex> lock(impl_->mutex);
  return impl_->use;
}
```
<!-- context:end -->

## Connections
- [[GpuEvaluator]] - `method` [EXTRACTED]
- [[GpuUse_5]] - `references` [EXTRACTED]
- [[GpuUse_6]] - `references` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_275