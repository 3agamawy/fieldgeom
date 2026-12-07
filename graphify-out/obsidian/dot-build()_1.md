---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 162"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# .build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::build` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:38](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:38)

```cpp
  // Builds them on the card, from brep::brick_tables(). The bits are those of brep::build_bricks().
  static std::unique_ptr<BrickEngine> build(const brep::brick::Tables& tables, double& seconds,
                                            std::string& why, int device = 0);
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_162