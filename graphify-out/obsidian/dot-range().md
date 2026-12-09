---
source_file: "src/api/formula_evaluator.h"
type: "code"
community: "Community 353"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_353
---

# .range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::FormulaEvaluator::range` · in [[formula_evaluator.h]] · [src/api/formula_evaluator.h:32](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/formula_evaluator.h:32)

```cpp
  void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override;
```

Defined at [src/api/formula_evaluator.cpp:144](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/formula_evaluator.cpp:144):

```cpp
void FormulaEvaluator::range(std::span<const Box3> boxes, std::span<eval::Range> out) const {
  reference_->range(boxes, out);
}
```
<!-- context:end -->

## Connections
- [[dot-range()_2]] - `calls` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[FormulaEvaluator]] - `method` [EXTRACTED]
- [[Range_7]] - `references` [EXTRACTED]
- [[formula_evaluator.cpp]] - `contains` [EXTRACTED]
- [[span_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_353