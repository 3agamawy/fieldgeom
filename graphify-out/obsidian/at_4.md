---
source_file: "include/fieldgeom/view/witness.h"
type: "code"
community: "Community 14"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_14
---

# at

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.h]] · [include/fieldgeom/view/witness.h:51](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/witness.h:51)

```cpp
  Vec3 along;       // of unit length, at a right angle to the normal, from the point to the line
  double at = 0.0;  // the line is dot(x - point, along) = at, mm. Above 0, under the footprint
```
<!-- context:end -->

## Connections
- [[End]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_14