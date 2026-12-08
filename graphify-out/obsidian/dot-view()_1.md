---
source_file: "include/fieldgeom/compile/formula.h"
type: "code"
community: "Community 259"
location: "L28"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_259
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
- [[dot-ask()_1]] - `calls` [INFERRED]
- [[dot-load()_1]] - `calls` [INFERRED]
- [[Formula]] - `method` [EXTRACTED]
- [[View_5]] - `references` [EXTRACTED]
- [[check()_4]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_259