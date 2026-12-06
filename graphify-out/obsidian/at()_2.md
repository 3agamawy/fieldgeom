---
source_file: "tests/prim_support.h"
type: "code"
community: "Expected Shell Data"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[prim_support.h]] · [tests/prim_support.h:66](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:66)

```cpp
inline Sample at(const Case& c, Vec3 p) { return fg::prim::eval(c.shape, c.k, IVec3(p)); }
```
<!-- context:end -->

## Connections
- [[Case]] - `references` [EXTRACTED]
- [[Sample_9]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data