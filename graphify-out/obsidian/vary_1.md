---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 60"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# vary

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:31](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:31)

```cpp
  // How much the second derivatives of half the squared distance (ss, st and tt) can differ between
  // two places, for a point on the piece itself. What a point farther off adds is worked out for
  // each point, and `loss` is what rounding does to that, times the distance.
  float vary[3];
```
<!-- context:end -->

## Connections
- [[Piece_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_60