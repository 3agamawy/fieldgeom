---
source_file: "include/fieldgeom/view/witness.h"
type: "code"
community: "Community 246"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# within_mm

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.h]] · [include/fieldgeom/view/witness.h:86](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/witness.h:86)

```cpp
  double spacing = 0.0;            // the side of a cell, mm. 0: as CellOptions::size
  double tolerance = 0.0;          // how far a witness may be from the surface, mm. 0: spacing / 64
  double within_mm = 0.0;          // eval::EvalOptions::within_mm
```
<!-- context:end -->

## Connections
- [[WitnessOptions]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246