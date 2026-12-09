---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 142"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_142
---

# .DesignBricks()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignBricks::DesignBricks` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:65](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:65)

```cpp
  DesignBricks(std::shared_ptr<const Scene> scene, unsigned threads, std::uint64_t memory = 0)
      : scene_(std::move(scene)), threads_(threads), memory_(memory) {}
```
<!-- context:end -->

## Connections
- [[DesignBricks]] - `method` [EXTRACTED]
- [[Scene_10]] - `references` [EXTRACTED]
- [[shared_ptr_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_142