---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 152"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_152
---

# .join()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::join` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:51](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:51)

```cpp
  // Several solids on one card, answered as one (brep/brick_scene.h). Answer::solid and
  // Score::solid are then numbers of places.
  static std::unique_ptr<BrickEngine> join(std::vector<std::shared_ptr<BrickEngine>> solids,
                                           std::span<const Place> places, std::string& why);
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_152