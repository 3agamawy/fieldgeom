---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 69"
location: "L71"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_69
---

# .designs()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::designs` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:71](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:71)

```cpp
  // Designs by their formulas, in place of those before. They are only copied, so thousands of
  // versions take milliseconds. From then on score() holds every pose against its Pose::design too,
  // beside the solids, which stay as they are.
  virtual bool designs(std::span<const prim::formula::View> designs, std::string& why) = 0;
```
<!-- context:end -->

## Connections
- [[dot-load()_1]] - `calls` [INFERRED]
- [[BrickEngine]] - `method` [EXTRACTED]
- [[check()_4]] - `calls` [INFERRED]
- [[load()_2]] - `calls` [INFERRED]
- [[versions()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_69