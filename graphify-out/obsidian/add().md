---
source_file: "src/brep/patch_math.h"
type: "code"
community: "Community 153"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_math.h]] · [src/brep/patch_math.h:22](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_math.h:22)

```cpp
inline void add(Control& to, double s, const Control& a) {
  to.x += s * a.x;
  to.y += s * a.y;
  to.z += s * a.z;
  to.w += s * a.w;
}
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[evaluate()]] - `calls` [EXTRACTED]
- [[patch_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153