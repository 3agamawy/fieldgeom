---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 60"
location: "L193"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# least_form()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:193](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:193)

```cpp
// The least that x a^2 + y b^2 - 2 m |a b| can be for a = 1 and b from 0 to 1.
FG_HD float least_form(float x, float y, float m) {
  const float at = y > m ? m / y : 1.0F;
  return x + (y * at - 2.0F * m) * at;
}
```
<!-- context:end -->

## Connections
- [[FG_HD_5]] - `references` [EXTRACTED]
- [[brick_patch.h]] - `contains` [EXTRACTED]
- [[patch_foot()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_60