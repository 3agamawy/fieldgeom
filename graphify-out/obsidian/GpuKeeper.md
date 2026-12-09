---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 248"
location: "L83"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# GpuKeeper

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuKeeper` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:83](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:83)

```cpp
// The evaluators of the scene that was asked about last, so that the next job on it need not
// prepare it again.
struct GpuKeeper {
  std::shared_ptr<CardEvaluator> get(const std::shared_ptr<const Scene>& scene, Way way,
                                     unsigned threads, std::string& why);

 private:
  struct Kept {
    bool tried = false;
    std::shared_ptr<CardEvaluator> evaluator;
    std::string why;
  };
  std::mutex mutex_;
  std::shared_ptr<const compile::Program> program_;
  std::array<Kept, 3> kept_;
  std::shared_ptr<DesignBricks> bricks_;
  std::shared_ptr<FormulaCard> card_ = std::make_shared<FormulaCard>();
};
```
<!-- context:end -->

## Connections
- [[dot-get()_3]] - `method` [EXTRACTED]
- [[DesignBricks]] - `references` [EXTRACTED]
- [[FormulaCard]] - `references` [EXTRACTED]
- [[Kept_1]] - `defines` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[array_7]] - `references` [EXTRACTED]
- [[bricks_]] - `defines` [EXTRACTED]
- [[card__1]] - `defines` [EXTRACTED]
- [[gpu_evaluator.h]] - `contains` [EXTRACTED]
- [[mutex_3]] - `references` [EXTRACTED]
- [[mutex__4]] - `defines` [EXTRACTED]
- [[program__1]] - `defines` [EXTRACTED]
- [[shared_ptr_8]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248