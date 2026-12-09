---
source_file: "src/api/formula_evaluator.cpp"
type: "code"
community: "Community 148"
location: "L154"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_148
---

# FormulaEvaluator::use()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::FormulaEvaluator::use` · in [[formula_evaluator.cpp]] · [src/api/formula_evaluator.cpp:154](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/formula_evaluator.cpp:154)

```cpp
GpuUse FormulaEvaluator::use() const {
  const std::lock_guard<std::mutex> lock(mutex_);
  return use_;
}
```
<!-- context:end -->

## Connections
- [[FormulaEvaluator]] - `method` [EXTRACTED]
- [[GpuUse_2]] - `references` [EXTRACTED]
- [[formula_evaluator.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_148