---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 60"
location: "L190"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# in_piece()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:190](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:190)

```cpp
FG_HD float in_piece(float x) { return smaller(larger(x, -0.5F), 0.5F); }
```
<!-- context:end -->

## Connections
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[brick_patch.h]] - `contains` [EXTRACTED]
- [[larger()]] - `calls` [INFERRED]
- [[patch_foot()]] - `calls` [EXTRACTED]
- [[smaller()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_60