---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 200"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_200
---

# .take()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::CardBudget::take` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:78](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:78)

```cpp
  void take(const void* who, std::uint64_t bytes);
```

Defined at [src/api/gpu_evaluator.cpp:510](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:510):

```cpp
void CardBudget::take(const void* who, std::uint64_t bytes) {
  const std::lock_guard<std::mutex> lock(mutex_);
  taken_.emplace_back(who, bytes);
}
```
<!-- context:end -->

## Connections
- [[dot-get()_1]] - `calls` [INFERRED]
- [[CardBudget]] - `method` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_200