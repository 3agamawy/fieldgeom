---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 69"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# .swap()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::swap` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:71](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:71)

```cpp
  // In place of its bricks, another part of the same bricks (brep::split_bricks()). The tables
  // stay. Only for an engine of one solid where it was read, made by create().
  virtual bool swap(const brep::Bricks& part, std::string& why) = 0;
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69