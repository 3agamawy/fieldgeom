---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 337"
location: "L92"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_337
---

# .get()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuKeeper::get` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:92](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:92)

```cpp
  std::shared_ptr<CardEvaluator> get(const std::shared_ptr<const Scene>& scene, Way way,
                                     unsigned threads, std::string& why);
```

Defined at [src/api/gpu_evaluator.cpp:367](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:367):

```cpp
std::shared_ptr<CardEvaluator> GpuKeeper::get(const std::shared_ptr<const Scene>& scene, Way way,
                                              unsigned threads, std::string& why) {
  const std::lock_guard<std::mutex> lock(mutex_);
  if (program_ != scene->program) {
    kept_ = {};  // the room on the card first
    bricks_ = std::make_shared<DesignBricks>(scene, threads, memory_);
    program_ = scene->program;
  }
  const bool design = scene->faces != nullptr;
  Kept& k = kept_[static_cast<std::size_t>(design ? way : Way::Faces)];
  if (!k.tried) {
    k.tried = true;
    if (design && way != Way::Faces) {
      k.evaluator = FormulaEvaluator::create(scene, way == Way::Exact ? bricks_ : nullptr, threads,
                                             card_, k.why);
    }
    if (k.evaluator == nullptr && (!design || way != Way::Formula)) {
      k.evaluator = bricks_->get(k.why);
    }
  }
  why = k.evaluator != nullptr ? "" : k.why;
  return k.evaluator;
}
```
<!-- context:end -->

## Connections
- [[dot-Chosen()]] - `calls` [INFERRED]
- [[dot-create()_1]] - `calls` [EXTRACTED]
- [[dot-get()_1]] - `calls` [INFERRED]
- [[CardEvaluator]] - `references` [EXTRACTED]
- [[GpuKeeper]] - `method` [EXTRACTED]
- [[Scene_21]] - `references` [EXTRACTED]
- [[Way]] - `references` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_28]] - `references` [EXTRACTED]
- [[string_78]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_337