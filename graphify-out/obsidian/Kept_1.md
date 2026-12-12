---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 169"
location: "L135"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_169
---

# Kept

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuKeeper::Kept` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:135](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:135)

```cpp
  struct Kept {
    bool tried = false;
    std::shared_ptr<CardEvaluator> evaluator;
    std::string why;
  };
```
<!-- context:end -->

## Connections
- [[CardEvaluator]] - `references` [EXTRACTED]
- [[GpuKeeper]] - `contains` [EXTRACTED]
- [[Held_1]] - `references` [EXTRACTED]
- [[evaluator_1]] - `defines` [EXTRACTED]
- [[shared_ptr_12]] - `references` [EXTRACTED]
- [[string_34]] - `references` [EXTRACTED]
- [[tried]] - `defines` [EXTRACTED]
- [[why_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_169