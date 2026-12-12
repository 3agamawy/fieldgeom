---
source_file: "src/api/formula_evaluator.h"
type: "code"
community: "Community 200"
location: "L24"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_200
---

# .create()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::FormulaEvaluator::create` · in [[formula_evaluator.h]] · [src/api/formula_evaluator.h:24](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/formula_evaluator.h:24)

```cpp
  // Null, with `why`: there is no card, or the design has no such formula.
  static std::shared_ptr<FormulaEvaluator> create(std::shared_ptr<const Scene> scene,
                                                  std::shared_ptr<DesignBricks> faces,
                                                  unsigned threads,
                                                  std::shared_ptr<FormulaCard> card,
                                                  std::string& why);
```

Defined at [src/api/formula_evaluator.cpp:25](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/formula_evaluator.cpp:25):

```cpp
std::shared_ptr<FormulaEvaluator> FormulaEvaluator::create(std::shared_ptr<const Scene> scene,
                                                           std::shared_ptr<DesignBricks> faces,
                                                           unsigned threads,
                                                           std::shared_ptr<FormulaCard> card,
                                                           std::string& why) {
  const Clock::time_point start = Clock::now();
  auto out = std::make_shared<FormulaEvaluator>();
  if (!compile::make_formula(*scene->program, out->formula_, why)) return nullptr;
  compile::make_edges(*scene->program, out->formula_);
  out->card_ = std::move(card);
  {
    const std::lock_guard<std::mutex> lock(out->card_->mutex);
    out->id_ = out->card_->next++;
    if (!out->load(why)) return nullptr;
    out->use_.device = out->card_->engine->device();
  }
  out->reference_ = eval::make_reference_evaluator(scene->program, threads);
  out->scene_ = std::move(scene);
  out->threads_ = threads;
  out->faces_ = std::move(faces);
  out->use_.used = true;
  out->use_.preparing = since(start);
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-get()_3]] - `calls` [EXTRACTED]
- [[DesignBricks]] - `references` [EXTRACTED]
- [[FormulaCard]] - `references` [EXTRACTED]
- [[FormulaEvaluator]] - `method` [EXTRACTED]
- [[Scene_18]] - `references` [EXTRACTED]
- [[formula_evaluator.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_22]] - `references` [EXTRACTED]
- [[since()_4]] - `calls` [EXTRACTED]
- [[string_51]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_200