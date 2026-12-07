---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 188"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# EvalOptions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::eval::EvalOptions` · in [[evaluator.h]] · [include/fieldgeom/eval/evaluator.h:66](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/eval/evaluator.h:66)

```cpp
struct EvalOptions {
  bool gradient = true;
  Certify certify = Certify::Witness;
  double exact_tolerance_mm = 0.0;
  std::uint32_t exact_budget = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-eval()_2]] - `references` [EXTRACTED]
- [[Certify]] - `references` [EXTRACTED]
- [[Engineevaluate()]] - `references` [EXTRACTED]
- [[EvalJobImpl]] - `references` [EXTRACTED]
- [[certify_1]] - `defines` [EXTRACTED]
- [[evaluate()_1]] - `references` [EXTRACTED]
- [[evaluate_with()]] - `references` [EXTRACTED]
- [[evaluator.h]] - `contains` [EXTRACTED]
- [[exact_budget]] - `defines` [EXTRACTED]
- [[exact_tolerance_mm]] - `defines` [EXTRACTED]
- [[gradient_3]] - `defines` [EXTRACTED]
- [[probe()]] - `references` [EXTRACTED]
- [[uint32_t_20]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188