---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 253"
location: "L632"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_253
---

# Plain

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::Plain` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:632](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:632)

```cpp
// Without a kOffset the facts follow from the value: in the air it is never too much, and in the
// metal never too little. (The larger of two values and the lesser one keep that.) So only the
// value is worked out. A distance that is then exact is found out by a look, as everywhere.
struct Plain {
  float lo, hi;
  std::uint32_t step;
};
```
<!-- context:end -->

## Connections
- [[active_in()]] - `references` [EXTRACTED]
- [[greatest()]] - `references` [EXTRACTED]
- [[grown()_2]] - `references` [EXTRACTED]
- [[hi_10]] - `defines` [EXTRACTED]
- [[least()_1]] - `references` [EXTRACTED]
- [[lo_11]] - `defines` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_1]] - `references` [EXTRACTED]
- [[step_2]] - `defines` [EXTRACTED]
- [[uint32_t_38]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_253