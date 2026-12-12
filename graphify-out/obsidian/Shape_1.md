---
source_file: "include/fieldgeom/compile/formula.h"
type: "code"
community: "Community 25"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_25
---

# Shape

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Formula::Shape` · in [[compileformula.h]] · [include/fieldgeom/compile/formula.h:23](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/formula.h:23)

```cpp
  // A simple shape in its place, in float64: q = turn * (p - at), and sizes in world millimetres.
  struct Shape {
    double at[3] = {0.0, 0.0, 0.0};
    double turn[3][3] = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
    double k[4] = {0.0, 0.0, 0.0, 0.0};
    double round = 0.0;  // of a plate
    std::uint32_t kind = 0;
  };
```
<!-- context:end -->

## Connections
- [[Formula]] - `contains` [EXTRACTED]
- [[at_19]] - `defines` [EXTRACTED]
- [[k_4]] - `defines` [EXTRACTED]
- [[kind_19]] - `defines` [EXTRACTED]
- [[round_3]] - `defines` [EXTRACTED]
- [[turn_5]] - `defines` [EXTRACTED]
- [[uint32_t_51]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_25