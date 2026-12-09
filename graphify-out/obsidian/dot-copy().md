---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 162"
location: "L92"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# .copy()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::copy` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:92](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:92)

```cpp
  // The bricks, back from the card. Bricks::set is left alone. Not for joined solids.
  virtual bool copy(brep::Bricks& out, std::string& why) = 0;
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `method` [EXTRACTED]
- [[run()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_162