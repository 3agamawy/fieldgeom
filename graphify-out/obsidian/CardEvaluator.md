---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 292"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_292
---

# CardEvaluator

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::CardEvaluator` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:22](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:22)

```cpp
// An evaluator that uses the card.
class CardEvaluator : public eval::Evaluator {
 public:
  virtual GpuUse use() const = 0;  // since it was made
};
```
<!-- context:end -->

## Connections
- [[dot-get()_3]] - `references` [EXTRACTED]
- [[dot-use()]] - `method` [EXTRACTED]
- [[Chosen]] - `references` [EXTRACTED]
- [[Evaluator]] - `inherits` [EXTRACTED]
- [[FormulaEvaluator]] - `inherits` [EXTRACTED]
- [[GpuEvaluator]] - `inherits` [EXTRACTED]
- [[Kept_1]] - `references` [EXTRACTED]
- [[gpu_evaluator.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_292