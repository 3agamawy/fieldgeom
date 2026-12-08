---
source_file: "include/fieldgeom/api/simulate.h"
type: "code"
community: "Community 150"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_150
---

# preparing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[apisimulate.h]] · [include/fieldgeom/api/simulate.h:75](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/simulate.h:75)

```cpp
  std::size_t prepared = 0;  // of those, the ones that were not ready from the last call
  bool copied = false;       // the motions had to go to the card
  double preparing = 0.0;    // seconds for the solids
```
<!-- context:end -->

## Connections
- [[SimulationResult]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_150