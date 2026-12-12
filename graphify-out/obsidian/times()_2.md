---
source_file: "src/brep/patch_math.h"
type: "code"
community: "Community 153"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# times()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_math.h]] · [src/brep/patch_math.h:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_math.h:21)

```cpp
inline Control times(double s, const Control& a) { return {s * a.x, s * a.y, s * a.z, s * a.w}; }
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[one_low_point()]] - `calls` [EXTRACTED]
- [[patch_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153