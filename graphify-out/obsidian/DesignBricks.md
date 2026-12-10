---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 218"
location: "L92"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_218
---

# DesignBricks

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignBricks` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:92](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:92)

```cpp
// The faces of a design on the card, made the first time somebody needs them, within what the
// budget allows then. Its memory goes back to the budget when it is destroyed.
class DesignBricks {
 public:
  DesignBricks(std::shared_ptr<const Scene> scene, unsigned threads,
               std::shared_ptr<CardBudget> budget)
      : scene_(std::move(scene)), threads_(threads), budget_(std::move(budget)) {}
  ~DesignBricks();
  DesignBricks(const DesignBricks&) = delete;
  DesignBricks& operator=(const DesignBricks&) = delete;
  std::shared_ptr<GpuEvaluator> get(std::string& why);
  std::shared_ptr<GpuEvaluator> made() const;  // null: not yet
  // Not made for lack of memory: the bytes they would need at least. 0 otherwise.
  std::uint64_t needed() const;

 private:
  std::shared_ptr<const Scene> scene_;
  unsigned threads_;
  std::shared_ptr<CardBudget> budget_;
  mutable std::mutex mutex_;
  bool tried_ = false;
  std::shared_ptr<GpuEvaluator> made_;
  std::string why_;
  std::uint64_t needed_ = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-DesignBricks()]] - `method` [EXTRACTED]
- [[dot-create()_1]] - `references` [EXTRACTED]
- [[dot-get()_1]] - `method` [EXTRACTED]
- [[dot-made()]] - `method` [EXTRACTED]
- [[dot-needed()]] - `method` [EXTRACTED]
- [[dot-operator=()_1]] - `method` [EXTRACTED]
- [[CardBudget]] - `references` [EXTRACTED]
- [[FormulaEvaluator]] - `references` [EXTRACTED]
- [[GpuEvaluator]] - `references` [EXTRACTED]
- [[Held]] - `references` [EXTRACTED]
- [[Scene_13]] - `references` [EXTRACTED]
- [[budget__3]] - `defines` [EXTRACTED]
- [[gpu_evaluator.h]] - `contains` [EXTRACTED]
- [[mutex_2]] - `references` [EXTRACTED]
- [[mutex__5]] - `defines` [EXTRACTED]
- [[scene__1]] - `defines` [EXTRACTED]
- [[shared_ptr_19]] - `references` [EXTRACTED]
- [[string_42]] - `references` [EXTRACTED]
- [[threads__3]] - `defines` [EXTRACTED]
- [[tried__1]] - `defines` [EXTRACTED]
- [[uint64_t_8]] - `references` [EXTRACTED]
- [[why__1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_218