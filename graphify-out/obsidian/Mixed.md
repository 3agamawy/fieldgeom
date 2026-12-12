---
source_file: "include/fieldgeom/mesh/export.h"
type: "code"
community: "Community 394"
location: "L92"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_394
---

# Mixed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.h]] · [include/fieldgeom/mesh/export.h:92](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/export.h:92)

```cpp
  Convex,   // an outside edge: the material is the narrow side
  Concave,  // an inside edge: the air is the narrow side. A tool leaves a round here
  Mixed     // of a whole edge: its points are not all of one kind
};
```
<!-- context:end -->

## Connections
- [[CreaseKind]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_394