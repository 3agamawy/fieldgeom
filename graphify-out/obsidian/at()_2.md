---
source_file: "tests/prim_support.h"
type: "code"
community: "Diagnostics Test Helpers"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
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
- [[Sample_7]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers