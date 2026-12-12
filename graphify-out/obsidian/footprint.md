---
source_file: "include/fieldgeom/view/witness.h"
type: "code"
community: "Community 138"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_138
---

# footprint

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.h]] · [include/fieldgeom/view/witness.h:65](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/witness.h:65)

```cpp
  double bound = 0.0;  // the surface is no farther from `point` than this, mm
  eval::Status status = eval::Status::Unknown;  // of the field's answer at the point
  double footprint = 0.0;  // every point of the surface in its cell is within this of it, mm
```
<!-- context:end -->

## Connections
- [[Witness]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_138