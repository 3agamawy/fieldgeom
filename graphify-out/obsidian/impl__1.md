---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 325"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_325
---

# impl_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:46](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:46)

```cpp
  std::unique_ptr<Impl> impl_;
```

Defined at [src/api/gpu_evaluator.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:32):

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
- [[card_1]] - `defines` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[leaf_16]] - `defines` [EXTRACTED]
- [[mutex_14]] - `defines` [EXTRACTED]
- [[mutex_7]] - `references` [EXTRACTED]
- [[program_6]] - `defines` [EXTRACTED]
- [[reference_2]] - `defines` [EXTRACTED]
- [[shared_ptr_26]] - `references` [EXTRACTED]
- [[slack_5]] - `defines` [EXTRACTED]
- [[uint32_t_64]] - `references` [EXTRACTED]
- [[unique_ptr_13]] - `references` [EXTRACTED]
- [[use_5]] - `defines` [EXTRACTED]
- [[vector_86]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_325