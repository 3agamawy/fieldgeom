---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 207"
location: "L103"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_207
---

# .needed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignBricks::needed` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:103](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:103)

```cpp
  // Not made for lack of memory: the bytes they would need at least. 0 otherwise.
  std::uint64_t needed() const;
```

Defined at [src/api/gpu_evaluator.cpp:558](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:558):

```cpp
std::uint64_t DesignBricks::needed() const {
  const std::lock_guard<std::mutex> lock(mutex_);
  return needed_;
}
```
<!-- context:end -->

## Connections
- [[DesignBricks]] - `method` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_207