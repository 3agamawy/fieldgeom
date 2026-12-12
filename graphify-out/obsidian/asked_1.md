---
source_file: "include/fieldgeom/view/witness.h"
type: "code"
community: "Community 138"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_138
---

# asked

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.h]] · [include/fieldgeom/view/witness.h:101](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/witness.h:101)

```cpp
  std::vector<Cell> open;       // cells without a witness, sorted
  double tolerance = 0.0;       // the one that was used
  std::uint64_t asked = 0;      // points the field was asked about, the cells' included
```
<!-- context:end -->

## Connections
- [[WitnessCache]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_138