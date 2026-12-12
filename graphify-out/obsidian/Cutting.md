---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 440"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_440
---

# Cutting

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:40](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:40)

```cpp
  Apart,     // the least distance is certainly above 0
  Touching,  // 0 is not excluded: they touch, or they are closer than `most`
  Cutting    // a point is certainly inside both
};
```
<!-- context:end -->

## Connections
- [[Relation_1]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_440