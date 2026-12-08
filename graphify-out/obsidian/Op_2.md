---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 273"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_273
---

# Op

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::Op` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:44](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:44)

```cpp
enum Op : std::uint16_t {
  kLoad,     // a new value: the shape. The one before waits
  kMinLeaf,  // with the shape
  kMaxLeaf,
  kMinTop,  // with the value that waited last
  kMaxTop,
  kOffset  // by k[0], which can be k[1] off
};
```
<!-- context:end -->

## Connections
- [[kLoad]] - `case_of` [EXTRACTED]
- [[kMaxLeaf]] - `case_of` [EXTRACTED]
- [[kMaxTop]] - `case_of` [EXTRACTED]
- [[kMinLeaf]] - `case_of` [EXTRACTED]
- [[kMinTop]] - `case_of` [EXTRACTED]
- [[kOffset]] - `case_of` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_273