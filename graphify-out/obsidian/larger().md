---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L145"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# larger()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:145](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:145)

```cpp
FG_HD float larger(float a, float b) { return a < b ? b : a; }
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[evaluate()_2]] - `calls` [EXTRACTED]
- [[grow()_3]] - `calls` [INFERRED]
- [[score_pose()]] - `calls` [INFERRED]
- [[settle_side()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86