---
source_file: "src/api/formula_evaluator.h"
type: "code"
community: "Community 259"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_259
---

# .load()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::FormulaEvaluator::load` · in [[formula_evaluator.h]] · [src/api/formula_evaluator.h:38](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/formula_evaluator.h:38)

```cpp
  // Puts the formula on the card, unless it is there. The card is locked.
  bool load(std::string& why) const;
```

Defined at [src/api/formula_evaluator.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/formula_evaluator.cpp:49):

```cpp
bool FormulaEvaluator::load(std::string& why) const {
  FormulaCard& c = *card_;
  if (c.engine == nullptr) c.engine = gpu::BrickEngine::empty(why);
  if (c.engine == nullptr) return false;
  if (c.loaded == id_) return true;
  c.loaded = 0;
  const f::View view = formula_.view();
  if (!c.engine->designs(std::span(&view, 1), why)) {
    c.engine = nullptr;  // one that failed once is of no use
    return false;
  }
  c.loaded = id_;
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-designs()]] - `calls` [INFERRED]
- [[dot-eval()]] - `calls` [INFERRED]
- [[dot-view()_1]] - `calls` [INFERRED]
- [[FormulaEvaluator]] - `method` [EXTRACTED]
- [[formula_evaluator.cpp]] - `contains` [EXTRACTED]
- [[string_47]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_259