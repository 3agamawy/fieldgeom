---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 183"
location: "L284"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_183
---

# stretch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:284](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:284)

```cpp
  float off;      // the distance along n
  float sense;    // +1: n points out of the solid. -1: into it
  float stretch;  // how much a small error across an axis grows on the way to the surface
```
<!-- context:end -->

## Connections
- [[FootF]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_183