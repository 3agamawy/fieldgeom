---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 162"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# .evaluate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::evaluate` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:43](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:43)

```cpp
  // As brep::evaluate. False: the card failed, and `why` says how. Then `out` means nothing.
  virtual bool evaluate(std::span<const Vec3> points, std::span<brep::brick::Answer> out,
                        BrickTimes& times, std::string& why) = 0;
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `method` [EXTRACTED]
- [[run()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_162