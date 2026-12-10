---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 275"
location: "L129"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_275
---

# .get()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuKeeper::get` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:129](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:129)

```cpp
  // Null with `use.why`, and `use.needed` when it was for lack of memory.
  std::shared_ptr<CardEvaluator> get(const std::shared_ptr<const Scene>& scene, Way way,
                                     unsigned threads, GpuUse& use);
```

Defined at [src/api/gpu_evaluator.cpp:562](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:562):

```cpp
std::shared_ptr<CardEvaluator> GpuKeeper::get(const std::shared_ptr<const Scene>& scene, Way way,
                                              unsigned threads, GpuUse& use) {
  const std::lock_guard<std::mutex> lock(mutex_);
  auto it = std::find_if(held_.begin(), held_.end(),
                         [&](const Held& h) { return h.program == scene->program; });
  if (it == held_.end()) {
    Held h;
    h.program = scene->program;
    h.bricks = std::make_shared<DesignBricks>(scene, threads, budget_);
    held_.push_back(std::move(h));
    it = held_.end() - 1;
  }
  const bool design = scene->faces != nullptr;
  Kept& k = it->kept[static_cast<std::size_t>(design ? way : Way::Faces)];
  if (!k.tried) {
    k.tried = true;
    if (design && way != Way::Faces) {
      k.evaluator = FormulaEvaluator::create(scene, way == Way::Exact ? it->bricks : nullptr,
                                             threads, card_, k.why);
    }
    if (k.evaluator == nullptr && (!design || way != Way::Formula)) {
      k.evaluator = it->bricks->get(k.why);
    }
  }
  use.why = k.evaluator != nullptr ? "" : k.why;
  use.needed = k.evaluator != nullptr ? 0 : it->bricks->needed();
  return k.evaluator;
}
```
<!-- context:end -->

## Connections
- [[dot-Chosen()]] - `calls` [INFERRED]
- [[dot-create()_1]] - `calls` [EXTRACTED]
- [[CardEvaluator]] - `references` [EXTRACTED]
- [[GpuKeeper]] - `method` [EXTRACTED]
- [[GpuUse_5]] - `references` [EXTRACTED]
- [[GpuUse_6]] - `references` [EXTRACTED]
- [[Scene_18]] - `references` [EXTRACTED]
- [[Way]] - `references` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_275