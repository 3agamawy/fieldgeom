---
source_file: "src/api/formula_evaluator.h"
type: "code"
community: "Community 148"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_148
---

# waited_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_evaluator.h]] · [src/api/formula_evaluator.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/formula_evaluator.h:48)

```cpp
  mutable std::unique_ptr<eval::Evaluator> exact_;  // once it is needed
  mutable std::size_t waited_ = 0;                  // points left over so far
```
<!-- context:end -->

## Connections
- [[FormulaEvaluator]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_148