---
source_file: "include/fieldgeom/view/witness.h"
type: "code"
community: "Community 138"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_138
---

# tolerance

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.h]] · [include/fieldgeom/view/witness.h:100](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/witness.h:100)

```cpp
  std::vector<Witness> points;  // in the order of their cells
  std::vector<Cell> open;       // cells without a witness, sorted
  double tolerance = 0.0;       // the one that was used
```
<!-- context:end -->

## Connections
- [[WitnessCache]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_138