---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 208"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_208
---

# kArcHalf

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:64](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:64)

```cpp
  kDirect = 1,    // the axis is close: subtract the radius directly
  kArcMinor = 2,  // Circle: an arc of less than half a turn
  kArcHalf = 4,   // half a turn
```
<!-- context:end -->

## Connections
- [[Flag]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_208