---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 132"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# .range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuEvaluator::range` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:27](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:27)

```cpp
  void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override;
```

Defined at [src/api/gpu_evaluator.cpp:155](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:155):

```cpp
void GpuEvaluator::range(std::span<const Box3> boxes, std::span<eval::Range> out) const {
  impl_->reference->range(boxes, out);
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[GpuEvaluator]] - `method` [EXTRACTED]
- [[Range]] - `references` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[span_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132