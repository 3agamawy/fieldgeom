---
source_file: "include/fieldgeom/compile/formula.h"
type: "code"
community: "Community 150"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_150
---

# plates

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compileformula.h]] · [include/fieldgeom/compile/formula.h:36](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/formula.h:36)

```cpp
  bool spaces = false;                    // some are kSpace
  std::vector<std::uint32_t> from;        // per step: its leaf, or kPlateFrom + where in `plates`
  std::vector<std::vector<From>> plates;  // per plate: for each of its 18 faces
```
<!-- context:end -->

## Connections
- [[Formula]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_150