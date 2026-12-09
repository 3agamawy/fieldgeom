---
source_file: "include/fieldgeom/gpu/brick_engine.h"
type: "code"
community: "Community 336"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_336
---

# Place

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Place` · in [[brick_engine.h]] · [include/fieldgeom/gpu/brick_engine.h:36](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/gpu/brick_engine.h:36)

```cpp
// Solid number `solid` of a list, in a place: `at` is its own frame in the world, `box` its box in
// that frame. The same solid may stand in many places.
struct Place {
  std::uint32_t solid = 0;
  Frame3 at;
  Box3 box;
};
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[at_25]] - `defines` [EXTRACTED]
- [[box_17]] - `defines` [EXTRACTED]
- [[brick_engine.h]] - `contains` [EXTRACTED]
- [[solid_10]] - `defines` [EXTRACTED]
- [[uint32_t_65]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_336