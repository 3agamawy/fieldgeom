---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 60"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# root

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:35](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:35)

```cpp
  float stretch;       // a step of 1 in the plane of the parameters is at most this long
  float sense;         // +1: the cross product of the derivatives points out of the solid
  std::uint32_t root;  // in Patches::nodes. kNoTrim: all of the piece is inside the face
```
<!-- context:end -->

## Connections
- [[Piece_2]] - `defines` [EXTRACTED]
- [[inside_trim()]] - `calls` [EXTRACTED]
- [[patch_foot()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_60