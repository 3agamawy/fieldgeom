---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 207"
location: "L131"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_207
---

# .forget()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuKeeper::forget` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:131](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:131)

```cpp
  void forget(const compile::Program* program);
```

Defined at [src/api/gpu_evaluator.cpp:594](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:594):

```cpp
void GpuKeeper::forget(const compile::Program* program) {
  std::vector<Held> gone;  // destroyed outside the lock
  {
    const std::lock_guard<std::mutex> lock(mutex_);
    for (auto it = held_.begin(); it != held_.end();) {
      if (it->program.get() == program) {
        gone.push_back(std::move(*it));
        it = held_.erase(it);
      } else {
        ++it;
      }
    }
  }
}
```
<!-- context:end -->

## Connections
- [[Engineforget()]] - `calls` [INFERRED]
- [[GpuKeeper]] - `method` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_207