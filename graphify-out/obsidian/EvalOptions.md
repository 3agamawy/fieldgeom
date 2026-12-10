---
source_file: "include/fieldgeom/eval/evaluator.h"
type: "code"
community: "Community 378"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_378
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
  // Above 0: a certified value may be off by up to this, on top of what the gaps of the file
  // allow. An engine with a graphics card then answers there (api::EngineConfig), and the bound
  // it states holds both. 0: the answers are those of the reference.
  double within_mm = 0.0;
};
```
<!-- context:end -->

## Connections
- [[dot-eval()_7]] - `references` [EXTRACTED]
- [[dot-eval()]] - `references` [EXTRACTED]
- [[dot-eval()_1]] - `references` [EXTRACTED]
- [[dot-eval()_5]] - `references` [EXTRACTED]
- [[dot-eval()_6]] - `references` [EXTRACTED]
- [[Certify]] - `references` [EXTRACTED]
- [[Engineevaluate()]] - `references` [EXTRACTED]
- [[EvalJobImpl]] - `references` [EXTRACTED]
- [[certify_1]] - `defines` [EXTRACTED]
- [[evaluate()_4]] - `references` [EXTRACTED]
- [[evaluate_with()]] - `references` [EXTRACTED]
- [[evaluator.h]] - `contains` [EXTRACTED]
- [[exact_budget]] - `defines` [EXTRACTED]
- [[exact_tolerance_mm]] - `defines` [EXTRACTED]
- [[gradient_4]] - `defines` [EXTRACTED]
- [[probe()]] - `references` [EXTRACTED]
- [[uint32_t_64]] - `references` [EXTRACTED]
- [[within_mm]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_378