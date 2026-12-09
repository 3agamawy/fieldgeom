---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 142"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_142
---

# DesignBricks

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignBricks` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:63)

```cpp
// The faces of a design on the card, made the first time somebody needs them.
class DesignBricks {
 public:
  DesignBricks(std::shared_ptr<const Scene> scene, unsigned threads, std::uint64_t memory = 0)
      : scene_(std::move(scene)), threads_(threads), memory_(memory) {}
  std::shared_ptr<GpuEvaluator> get(std::string& why);
  std::shared_ptr<GpuEvaluator> made() const;  // null: not yet

 private:
  std::shared_ptr<const Scene> scene_;
  unsigned threads_;
  std::uint64_t memory_;
  mutable std::mutex mutex_;
  bool tried_ = false;
  std::shared_ptr<GpuEvaluator> made_;
  std::string why_;
};
```
<!-- context:end -->

## Connections
- [[dot-DesignBricks()]] - `method` [EXTRACTED]
- [[dot-create()_1]] - `references` [EXTRACTED]
- [[dot-get()_1]] - `method` [EXTRACTED]
- [[dot-made()]] - `method` [EXTRACTED]
- [[FormulaEvaluator]] - `references` [EXTRACTED]
- [[GpuEvaluator]] - `references` [EXTRACTED]
- [[GpuKeeper]] - `references` [EXTRACTED]
- [[Scene_10]] - `references` [EXTRACTED]
- [[gpu_evaluator.h]] - `contains` [EXTRACTED]
- [[memory_]] - `defines` [EXTRACTED]
- [[mutex_2]] - `references` [EXTRACTED]
- [[mutex__1]] - `defines` [EXTRACTED]
- [[scene_]] - `defines` [EXTRACTED]
- [[shared_ptr_10]] - `references` [EXTRACTED]
- [[string_74]] - `references` [EXTRACTED]
- [[threads__1]] - `defines` [EXTRACTED]
- [[tried_]] - `defines` [EXTRACTED]
- [[uint64_t_8]] - `references` [EXTRACTED]
- [[why_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_142