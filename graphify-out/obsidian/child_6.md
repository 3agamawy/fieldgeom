---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 60"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# child

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:57](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:57)

```cpp
  V3 lo[2], hi[2];         // the boxes of its two children, about Patches::x, y, z
  std::uint32_t child[2];  // with kIsPiece: a piece
```
<!-- context:end -->

## Connections
- [[PieceNode]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_60