---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 142"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_142
---

# .give_back()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::CardBudget::give_back` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:78](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:78)

```cpp
  void give_back(const void* who);
```

Defined at [src/api/gpu_evaluator.cpp:513](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:513):

```cpp
void CardBudget::give_back(const void* who) {
  const std::lock_guard<std::mutex> lock(mutex_);
  std::erase_if(taken_, [who](const auto& t) { return t.first == who; });
}
```
<!-- context:end -->

## Connections
- [[CardBudget]] - `method` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_142