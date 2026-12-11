---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 288"
location: "L480"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_288
---

# Near

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::Near` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:480](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:480)

```cpp
// The nearest place on a shape, as ways from the point.
struct Near {
  V to;    // there
  V hair;  // and from there a hair out of the shape: enough to be certain of the side
  float e;
  std::uint32_t face;
};
```
<!-- context:end -->

## Connections
- [[V]] - `references` [EXTRACTED]
- [[e_3]] - `defines` [EXTRACTED]
- [[face_21]] - `defines` [EXTRACTED]
- [[hair]] - `defines` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[to_5]] - `defines` [EXTRACTED]
- [[uint32_t_59]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_288