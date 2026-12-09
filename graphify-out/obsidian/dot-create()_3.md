---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 69"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# .create()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::create` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:53](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:53)

```cpp
  // Takes over bricks that the processor has built. `device` is below devices(). `limit`: the
  // bytes the engine may take on the card, for everything it keeps there, or kNoLimit.
  static std::unique_ptr<BrickEngine> create(const brep::Bricks& bricks, std::string& why,
                                             int device = 0, std::size_t limit = kNoLimit);
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69