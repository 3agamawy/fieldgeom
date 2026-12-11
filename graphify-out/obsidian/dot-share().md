---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 207"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_207
---

# .share()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::CardBudget::share` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:77](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:77)

```cpp
  // What the next scene may take: what is left less a quarter of the whole, kept for smaller
  // files, or all that is left once no more than that quarter is.
  std::uint64_t share() const;
```

Defined at [src/api/gpu_evaluator.cpp:506](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:506):

```cpp
std::uint64_t CardBudget::share() const {
  const MemoryUse u = use();
  const std::uint64_t left = u.used < u.allowed ? u.allowed - u.used : 0;
  const std::uint64_t kept = u.allowed / 4;
  return left > kept ? left - kept : left;
}
```
<!-- context:end -->

## Connections
- [[dot-get()_1]] - `calls` [INFERRED]
- [[CardBudget]] - `method` [EXTRACTED]
- [[TEST()_31]] - `calls` [INFERRED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_20]] - `references` [EXTRACTED]
- [[use_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_207