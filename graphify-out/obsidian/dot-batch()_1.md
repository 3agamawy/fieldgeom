---
source_file: "src/api/formula_evaluator.h"
type: "code"
community: "Community 148"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_148
---

# .batch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::FormulaEvaluator::batch` · in [[formula_evaluator.h]] · [src/api/formula_evaluator.h:33](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/formula_evaluator.h:33)

```cpp
  std::size_t batch() const override { return std::size_t{1} << 18; }
```
<!-- context:end -->

## Connections
- [[FormulaEvaluator]] - `method` [EXTRACTED]
- [[size_t_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_148