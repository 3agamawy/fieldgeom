---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L186"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# past()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:186](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:186)

```cpp
// How far x is outside lo..hi, with its sign.
FG_HD float past(float x, float lo, float hi) { return x < lo ? x - lo : (x > hi ? x - hi : 0.0F); }
```
<!-- context:end -->

## Connections
- [[FG_HD_8]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[evaluate()_5]] - `calls` [EXTRACTED]
- [[nearby()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86