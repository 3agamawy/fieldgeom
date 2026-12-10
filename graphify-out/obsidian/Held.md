---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 218"
location: "L140"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_218
---

# Held

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuKeeper::Held` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:140](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:140)

```cpp
  struct Held {
    std::shared_ptr<const compile::Program> program;
    std::array<Kept, 3> kept;
    std::shared_ptr<DesignBricks> bricks;
  };
```
<!-- context:end -->

## Connections
- [[DesignBricks]] - `references` [EXTRACTED]
- [[GpuKeeper]] - `defines` [EXTRACTED]
- [[Kept_1]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[array_9]] - `references` [EXTRACTED]
- [[bricks_2]] - `defines` [EXTRACTED]
- [[kept_3]] - `defines` [EXTRACTED]
- [[program_4]] - `defines` [EXTRACTED]
- [[shared_ptr_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_218