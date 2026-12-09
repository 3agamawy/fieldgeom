---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 69"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# .keep()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::keep` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:81](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:81)

```cpp
  // Copies poses to the card, where they stay: while score() is given the same span it does not
  // copy them again. Poses that were changed have to be kept again.
  virtual bool keep(std::span<const brep::brick::Pose> poses, std::string& why) = 0;
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `method` [EXTRACTED]
- [[compare()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_69