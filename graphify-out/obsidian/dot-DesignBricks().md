---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 295"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_295
---

# .DesignBricks()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignBricks::DesignBricks` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:59)

```cpp
  DesignBricks(std::shared_ptr<const Scene> scene, unsigned threads)
      : scene_(std::move(scene)), threads_(threads) {}
```
<!-- context:end -->

## Connections
- [[DesignBricks]] - `method` [EXTRACTED]
- [[Scene_19]] - `references` [EXTRACTED]
- [[shared_ptr_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_295