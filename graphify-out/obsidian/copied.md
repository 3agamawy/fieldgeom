---
source_file: "include/fieldgeom/api/simulate.h"
type: "code"
community: "Community 150"
location: "L74"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_150
---

# copied

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[apisimulate.h]] · [include/fieldgeom/api/simulate.h:74](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/simulate.h:74)

```cpp
  std::size_t solids = 0;    // in `around`, and the part if it is held by its faces
  std::size_t prepared = 0;  // of those, the ones that were not ready from the last call
  bool copied = false;       // the motions had to go to the card
```
<!-- context:end -->

## Connections
- [[SimulationResult]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_150