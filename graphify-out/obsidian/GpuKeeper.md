---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 142"
location: "L90"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_142
---

# GpuKeeper

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuKeeper` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:90](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:90)

```cpp
// The evaluators of the scene that was asked about last, so that the next job on it need not
// prepare it again.
struct GpuKeeper {
  explicit GpuKeeper(std::uint64_t memory = 0) : memory_(memory) {}
  std::shared_ptr<CardEvaluator> get(const std::shared_ptr<const Scene>& scene, Way way,
                                     unsigned threads, std::string& why);

 private:
  std::uint64_t memory_;  // EngineConfig::gpu_memory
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
- [[dot-GpuKeeper()]] - `method` [EXTRACTED]
- [[dot-get()_3]] - `method` [EXTRACTED]
- [[DesignBricks]] - `references` [EXTRACTED]
- [[FormulaCard]] - `references` [EXTRACTED]
- [[Kept_1]] - `defines` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[array_5]] - `references` [EXTRACTED]
- [[array_6]] - `references` [EXTRACTED]
- [[bricks_]] - `defines` [EXTRACTED]
- [[card_]] - `defines` [EXTRACTED]
- [[gpu_evaluator.h]] - `contains` [EXTRACTED]
- [[memory__1]] - `defines` [EXTRACTED]
- [[mutex_1]] - `references` [EXTRACTED]
- [[mutex__2]] - `defines` [EXTRACTED]
- [[program__1]] - `defines` [EXTRACTED]
- [[shared_ptr_9]] - `references` [EXTRACTED]
- [[uint64_t_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_142