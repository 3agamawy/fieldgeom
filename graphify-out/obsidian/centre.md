---
source_file: "include/fieldgeom/compile/formula.h"
type: "code"
community: "Community 140"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_140
---

# centre

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compileformula.h]] · [include/fieldgeom/compile/formula.h:37](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/formula.h:37)

```cpp
  std::vector<std::uint32_t> from;        // per step: its leaf, or kPlateFrom + where in `plates`
  std::vector<std::vector<From>> plates;  // per plate: for each of its 18 faces
  double centre[3] = {0.0, 0.0, 0.0};
```
<!-- context:end -->

## Connections
- [[Formula]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_140