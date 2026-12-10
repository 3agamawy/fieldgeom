---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 142"
location: "L74"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_142
---

# .use()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::CardBudget::use` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:74](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:74)

```cpp
  MemoryUse use() const;
```

Defined at [src/api/gpu_evaluator.cpp:497](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:497):

```cpp
MemoryUse CardBudget::use() const {
  const std::lock_guard<std::mutex> lock(mutex_);
  MemoryUse u;
  u.allowed = allowed_;
  u.from = from_;
  for (const auto& [who, bytes] : taken_) u.used += bytes;
  return u;
}
```
<!-- context:end -->

## Connections
- [[dot-memory()_2]] - `calls` [EXTRACTED]
- [[CardBudget]] - `method` [EXTRACTED]
- [[MemoryUse_2]] - `references` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_142