---
source_file: "include/fieldgeom/view/witness.h"
type: "code"
community: "Community 138"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_138
---

# patch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.h]] · [include/fieldgeom/view/witness.h:58](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/witness.h:58)

```cpp
  Vec3 normal;          // out of the material, of unit length. On an edge: of `patch`
  eval::PatchId patch;  // the 64-bit record of the face it lies on. On an edge: of one of them
```
<!-- context:end -->

## Connections
- [[Witness]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_138