---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 142"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_142
---

# building

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:81](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:81)

```cpp
  // Held while a scene's bricks are made, so that each sees what those before it took.
  std::mutex building;
```
<!-- context:end -->

## Connections
- [[CardBudget]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_142