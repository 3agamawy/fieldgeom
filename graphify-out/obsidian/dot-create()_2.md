---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 152"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_152
---

# .create()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::create` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:44](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:44)

```cpp
  // Takes over bricks that the processor has built. `device` is below devices().
  static std::unique_ptr<BrickEngine> create(const brep::Bricks& bricks, std::string& why,
                                             int device = 0);
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_152