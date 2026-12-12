---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 60"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# ends

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:36](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:36)

```cpp
  float sense;         // +1: the cross product of the derivatives points out of the solid
  std::uint32_t root;  // in Patches::nodes. kNoTrim: all of the piece is inside the face
  std::uint32_t ends;  // where the surface ends at a side of the piece: first and last s and t, as
```
<!-- context:end -->

## Connections
- [[Piece_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_60