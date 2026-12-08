---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L146"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# size()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:146](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:146)

```cpp
FG_HD float size(float x) { return x < 0.0F ? -x : x; }
```
<!-- context:end -->

## Connections
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[evaluate()_2]] - `calls` [EXTRACTED]
- [[foot_of()]] - `calls` [EXTRACTED]
- [[lookup()]] - `calls` [INFERRED]
- [[score_solid()]] - `calls` [INFERRED]
- [[side_of()_1]] - `calls` [EXTRACTED]
- [[sides()_1]] - `calls` [INFERRED]
- [[vote()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86