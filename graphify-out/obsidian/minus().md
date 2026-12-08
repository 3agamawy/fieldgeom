---
source_file: "src/brep/patch_math.h"
type: "code"
community: "Community 116"
location: "L18"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# minus()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_math.h]] · [src/brep/patch_math.h:18](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_math.h:18)

```cpp
inline Control minus(const Control& a, const Control& b) {
  return {a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w};
}
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[patch_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116