---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 253"
location: "L434"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_253
---

# Slot

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::Slot` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:434](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:434)

```cpp
struct Slot {
  float lo, hi;
  std::uint32_t facts;
  std::uint32_t step;  // the one that decides
};
```
<!-- context:end -->

## Connections
- [[at_least()]] - `references` [EXTRACTED]
- [[facts]] - `defines` [EXTRACTED]
- [[finish()]] - `references` [EXTRACTED]
- [[greatest()]] - `references` [EXTRACTED]
- [[grown()_3]] - `references` [EXTRACTED]
- [[hi_10]] - `defines` [EXTRACTED]
- [[inside()_1]] - `references` [EXTRACTED]
- [[least()_2]] - `references` [EXTRACTED]
- [[lo_11]] - `defines` [EXTRACTED]
- [[negated()]] - `references` [EXTRACTED]
- [[off_surface()]] - `references` [EXTRACTED]
- [[outside()]] - `references` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_1]] - `references` [EXTRACTED]
- [[step_3]] - `defines` [EXTRACTED]
- [[uint32_t_49]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_253