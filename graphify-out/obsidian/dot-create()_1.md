---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 162"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# .create()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::create` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:26](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:26)

```cpp
  // Takes over bricks that the processor has built.
  static std::unique_ptr<BrickEngine> create(const brep::Bricks& bricks, std::string& why);
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_162