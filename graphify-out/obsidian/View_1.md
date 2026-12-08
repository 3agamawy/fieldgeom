---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 211"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# View

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::View` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:72](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:72)

```cpp
struct View {
  const Step* steps = nullptr;
  std::uint32_t count = 0;
  double centre[3] = {0.0, 0.0, 0.0};
};
```
<!-- context:end -->

## Connections
- [[Step]] - `references` [EXTRACTED]
- [[centre_1]] - `defines` [EXTRACTED]
- [[count_9]] - `defines` [EXTRACTED]
- [[evaluate()_1]] - `references` [EXTRACTED]
- [[finish()]] - `references` [EXTRACTED]
- [[point()]] - `references` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[run()_1]] - `references` [EXTRACTED]
- [[step_at()]] - `references` [EXTRACTED]
- [[steps]] - `defines` [EXTRACTED]
- [[uint32_t_31]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211