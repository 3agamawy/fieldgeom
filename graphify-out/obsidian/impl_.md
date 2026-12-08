---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 124"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_124
---

# impl_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:35](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:35)

```cpp
  std::unique_ptr<Impl> impl_;
```

Defined at [src/api/gpu_evaluator.cpp:44](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:44):

```cpp
struct GpuEvaluator::Impl {
  std::shared_ptr<const compile::Program> program;
  std::unique_ptr<eval::Evaluator> reference;
  std::unique_ptr<gpu::BrickEngine> card;
  std::vector<std::uint32_t> leaf;  // of each place
  double slack = 0.0;               // what the gaps of the files add to every bound
  mutable std::mutex mutex;
  mutable GpuUse use;
};
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `references` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[GpuEvaluator]] - `defines` [EXTRACTED]
- [[GpuUse]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[card]] - `defines` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[leaf_2]] - `defines` [EXTRACTED]
- [[mutex_4]] - `defines` [EXTRACTED]
- [[mutex]] - `references` [EXTRACTED]
- [[program_2]] - `defines` [EXTRACTED]
- [[reference_1]] - `defines` [EXTRACTED]
- [[shared_ptr_3]] - `references` [EXTRACTED]
- [[slack]] - `defines` [EXTRACTED]
- [[uint32_t_8]] - `references` [EXTRACTED]
- [[unique_ptr_2]] - `references` [EXTRACTED]
- [[use_2]] - `defines` [EXTRACTED]
- [[vector_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_124