---
source_file: "include/fieldgeom/compile/formula.h"
type: "code"
community: "Community 25"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_25
---

# .view()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Formula::view` · in [[compileformula.h]] · [include/fieldgeom/compile/formula.h:28](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/formula.h:28)

```cpp
  prim::formula::View view() const {
    return {
        steps.data(), static_cast<std::uint32_t>(steps.size()), {centre[0], centre[1], centre[2]}};
  }
```
<!-- context:end -->

## Connections
- [[Formula]] - `method` [EXTRACTED]
- [[View_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_25