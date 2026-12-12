---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 453"
location: "L283"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_453
---

# Foot

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::Foot` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:283](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:283)

```cpp
// A nearest place on the leaf's surface, its face, and the direction out of the leaf there. At an
// edge that is between the directions of its faces, so that a hair along it is clear of both.
struct Foot {
  V at;
  V out;
  std::uint32_t face;
};
```
<!-- context:end -->

## Connections
- [[V]] - `references` [EXTRACTED]
- [[at_33]] - `defines` [EXTRACTED]
- [[face_39]] - `defines` [EXTRACTED]
- [[out_7]] - `defines` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[uint32_t_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_453