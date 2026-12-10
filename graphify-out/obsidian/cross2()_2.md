---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 60"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# cross2()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:94](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:94)

```cpp
FG_HD float cross2(const float* a, const float* b, const float* p) {
  return (b[0] - a[0]) * (p[1] - a[1]) - (b[1] - a[1]) * (p[0] - a[0]);
}
```
<!-- context:end -->

## Connections
- [[FG_HD_5]] - `references` [EXTRACTED]
- [[brick_patch.h]] - `contains` [EXTRACTED]
- [[inside_trim()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_60