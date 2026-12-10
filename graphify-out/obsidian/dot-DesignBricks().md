---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 218"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_218
---

# .DesignBricks()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignBricks::DesignBricks` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:94](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:94)

```cpp
  DesignBricks(std::shared_ptr<const Scene> scene, unsigned threads,
               std::shared_ptr<CardBudget> budget)
      : scene_(std::move(scene)), threads_(threads), budget_(std::move(budget)) {}
```
<!-- context:end -->

## Connections
- [[CardBudget]] - `references` [EXTRACTED]
- [[DesignBricks]] - `method` [EXTRACTED]
- [[Scene_13]] - `references` [EXTRACTED]
- [[shared_ptr_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_218