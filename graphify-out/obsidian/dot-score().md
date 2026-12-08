---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 69"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# .score()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::score` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:62](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:62)

```cpp
  // As brep::score, for the poses that `take` hands out. Only the scores come back.
  virtual bool score(std::span<const brep::brick::Ball> body,
                     std::span<const brep::brick::Pose> poses, float tolerance,
                     const TakePoses& take, std::span<brep::brick::Score> runs,
                     std::vector<brep::brick::Open>& open, std::string& why) = 0;
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `method` [EXTRACTED]
- [[steady()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_69