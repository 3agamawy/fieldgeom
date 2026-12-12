---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 142"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_142
---

# GpuKeeper

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuKeeper` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:126](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:126)

```cpp
// The evaluators of every scene that was asked about and not forgotten, so that the next job on
// one need not prepare it again (plans/P6.md, item 1).
struct GpuKeeper {
  explicit GpuKeeper(std::uint64_t memory = 0) : budget_(std::make_shared<CardBudget>(memory)) {}
  // Null with `use.why`, and `use.needed` when it was for lack of memory.
  std::shared_ptr<CardEvaluator> get(const std::shared_ptr<const Scene>& scene, Way way,
                                     unsigned threads, GpuUse& use);
  void forget(const compile::Program* program);
  MemoryUse memory() const { return budget_->use(); }

 private:
  struct Kept {
    bool tried = false;
    std::shared_ptr<CardEvaluator> evaluator;
    std::string why;
  };
  struct Held {
    std::shared_ptr<const compile::Program> program;
    std::array<Kept, 3> kept;
    std::shared_ptr<DesignBricks> bricks;
  };
  std::shared_ptr<CardBudget> budget_;
  std::mutex mutex_;
  std::vector<Held> held_;
  std::shared_ptr<FormulaCard> card_ = std::make_shared<FormulaCard>();
};
```
<!-- context:end -->

## Connections
- [[dot-GpuKeeper()]] - `method` [EXTRACTED]
- [[dot-forget()_1]] - `method` [EXTRACTED]
- [[dot-get()_3]] - `method` [EXTRACTED]
- [[dot-memory()_3]] - `method` [EXTRACTED]
- [[CardBudget]] - `references` [EXTRACTED]
- [[FormulaCard]] - `references` [EXTRACTED]
- [[Held_1]] - `defines` [EXTRACTED]
- [[Kept_1]] - `contains` [EXTRACTED]
- [[budget_]] - `defines` [EXTRACTED]
- [[card_]] - `defines` [EXTRACTED]
- [[gpu_evaluator.h]] - `contains` [EXTRACTED]
- [[mutex_1]] - `references` [EXTRACTED]
- [[mutex__2]] - `defines` [EXTRACTED]
- [[shared_ptr_15]] - `references` [EXTRACTED]
- [[vector_28]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_142