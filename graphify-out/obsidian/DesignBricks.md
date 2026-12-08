---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 295"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_295
---

# DesignBricks

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignBricks` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:57](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:57)

```cpp
// The faces of a design on the card, made the first time somebody needs them.
class DesignBricks {
 public:
  DesignBricks(std::shared_ptr<const Scene> scene, unsigned threads)
      : scene_(std::move(scene)), threads_(threads) {}
  std::shared_ptr<GpuEvaluator> get(std::string& why);
  std::shared_ptr<GpuEvaluator> made() const;  // null: not yet

 private:
  std::shared_ptr<const Scene> scene_;
  unsigned threads_;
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
- [[Scene_19]] - `references` [EXTRACTED]
- [[gpu_evaluator.h]] - `contains` [EXTRACTED]
- [[mutex_1]] - `references` [EXTRACTED]
- [[mutex__4]] - `defines` [EXTRACTED]
- [[scene__1]] - `defines` [EXTRACTED]
- [[shared_ptr_21]] - `references` [EXTRACTED]
- [[string_60]] - `references` [EXTRACTED]
- [[threads__4]] - `defines` [EXTRACTED]
- [[tried_]] - `defines` [EXTRACTED]
- [[why_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_295