---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 337"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_337
---

# .get()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignBricks::get` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:67](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:67)

```cpp
  std::shared_ptr<GpuEvaluator> get(std::string& why);
```

Defined at [src/api/gpu_evaluator.cpp:349](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:349):

```cpp
std::shared_ptr<GpuEvaluator> DesignBricks::get(std::string& why) {
  const std::lock_guard<std::mutex> lock(mutex_);
  if (!tried_) {
    tried_ = true;
    try {
      made_ = GpuEvaluator::create(scene_->field(), threads_, why_, memory_);
    } catch (const std::bad_alloc&) {
      why_ = "there is not enough memory for it";  // the reference needs far less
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
- [[dot-get()_3]] - `calls` [INFERRED]
- [[DesignBricks]] - `method` [EXTRACTED]
- [[GpuEvaluator]] - `references` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_27]] - `references` [EXTRACTED]
- [[string_77]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_337