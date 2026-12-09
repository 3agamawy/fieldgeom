---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 142"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_142
---

# Kept

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuKeeper::Kept` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:97](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:97)

```cpp
  std::uint64_t memory_;  // EngineConfig::gpu_memory
  struct Kept {
    bool tried = false;
    std::shared_ptr<CardEvaluator> evaluator;
    std::string why;
  };
```
<!-- context:end -->

## Connections
- [[CardEvaluator]] - `references` [EXTRACTED]
- [[GpuKeeper]] - `defines` [EXTRACTED]
- [[evaluator_1]] - `defines` [EXTRACTED]
- [[shared_ptr_9]] - `references` [EXTRACTED]
- [[string_14]] - `references` [EXTRACTED]
- [[tried]] - `defines` [EXTRACTED]
- [[why_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_142