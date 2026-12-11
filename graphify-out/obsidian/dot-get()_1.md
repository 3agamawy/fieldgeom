---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 207"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_207
---

# .get()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignBricks::get` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:100](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:100)

```cpp
  std::shared_ptr<GpuEvaluator> get(std::string& why);
```

Defined at [src/api/gpu_evaluator.cpp:525](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:525):

```cpp
std::shared_ptr<GpuEvaluator> DesignBricks::get(std::string& why) {
  const std::lock_guard<std::mutex> lock(mutex_);
  if (!tried_) {
    tried_ = true;
    const std::lock_guard<std::mutex> one_at_a_time(budget_->building);
    const std::uint64_t share = budget_->share();
    const MemoryUse before = budget_->use();
    try {
      if (share == 0) {
        why_ = "no memory is left for its bricks";
        needed_ = 1;
      } else {
        made_ = GpuEvaluator::create(scene_->field(), threads_, why_, share, &needed_);
      }
    } catch (const std::bad_alloc&) {
      why_ =
          "this program ran out of memory while making its bricks";  // the reference needs far less
    }
    if (made_ != nullptr) {
      // In parts of space, the card never holds more than the share at once.
      budget_->take(this, std::min(made_->use().memory, share));
    } else if (needed_ != 0) {
      why_ = "not enough memory for its bricks: they need at least " + megabytes(needed_) +
             ", and " + megabytes(share) + " of the " + megabytes(before.allowed) +
             " allowed could be given to them (" + megabytes(before.used) +
             " taken by other files). " + why_;
    }
  }
  if (made_ == nullptr) why = why_;
  return made_;
}
```
<!-- context:end -->

## Connections
- [[dot-create()_2]] - `calls` [EXTRACTED]
- [[dot-eval()]] - `calls` [INFERRED]
- [[dot-field()_1]] - `calls` [INFERRED]
- [[dot-share()]] - `calls` [INFERRED]
- [[dot-take()_1]] - `calls` [INFERRED]
- [[DesignBricks]] - `method` [EXTRACTED]
- [[GpuEvaluator]] - `references` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[megabytes()]] - `calls` [EXTRACTED]
- [[shared_ptr_18]] - `references` [EXTRACTED]
- [[string_51]] - `references` [EXTRACTED]
- [[use_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_207