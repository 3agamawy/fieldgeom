---
source_file: "include/fieldgeom/compile/formula.h"
type: "code"
community: "Community 140"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_140
---

# .source()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Formula::source` · in [[compileformula.h]] · [include/fieldgeom/compile/formula.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/formula.h:55)

```cpp
  // What an Answer's step and face are in the program.
  From source(std::uint32_t step, std::uint32_t face) const {
    const std::uint32_t f = from[step];
    return f < kPlateFrom ? From{f, face} : plates[f - kPlateFrom][face];
  }
```
<!-- context:end -->

## Connections
- [[dot-eval()]] - `calls` [INFERRED]
- [[Formula]] - `method` [EXTRACTED]
- [[From]] - `references` [EXTRACTED]
- [[uint32_t_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_140