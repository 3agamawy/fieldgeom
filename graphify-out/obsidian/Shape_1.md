---
source_file: "include/fieldgeom/compile/formula.h"
type: "code"
community: "Community 131"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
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
- [[at_4]] - `defines` [EXTRACTED]
- [[k]] - `defines` [EXTRACTED]
- [[kind_8]] - `defines` [EXTRACTED]
- [[round]] - `defines` [EXTRACTED]
- [[turn_3]] - `defines` [EXTRACTED]
- [[uint32_t_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131