---
source_file: "include/fieldgeom/compile/formula.h"
type: "code"
community: "Community 247"
location: "L42"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_247
---

# .view()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Formula::view` · in [[compileformula.h]] · [include/fieldgeom/compile/formula.h:42](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/formula.h:42)

```cpp
  prim::formula::View view() const {
    static constexpr prim::formula::Edge kNone{};
    return {steps.data(),
            static_cast<std::uint32_t>(steps.size()),
            with_edges ? static_cast<std::uint32_t>(edges.size()) : 0U,
            !with_edges ? nullptr : (edges.empty() ? &kNone : edges.data()),
            {centre[0], centre[1], centre[2]},
            spaces ? 1U : 0U,
            grown ? 1U : 0U,
            {cell[0], cell[1], cell[2]},
            nullptr};
  }
```
<!-- context:end -->

## Connections
- [[dot-Quick()]] - `calls` [INFERRED]
- [[dot-ask()_1]] - `calls` [INFERRED]
- [[dot-load()_1]] - `calls` [INFERRED]
- [[Formula]] - `method` [EXTRACTED]
- [[View_13]] - `references` [EXTRACTED]
- [[check()_4]] - `calls` [INFERRED]
- [[look()_1]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_247