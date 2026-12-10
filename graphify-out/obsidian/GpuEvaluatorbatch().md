---
source_file: "src/api/gpu_evaluator.cpp"
type: "code"
community: "Community 207"
location: "L428"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_207
---

# GpuEvaluator::batch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuEvaluator::batch` · in [[gpu_evaluator.cpp]] · [src/api/gpu_evaluator.cpp:428](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:428)

```cpp
std::size_t GpuEvaluator::batch() const { return std::size_t{1} << 18; }
```
<!-- context:end -->

## Connections
- [[GpuEvaluator]] - `method` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[size_t_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_207