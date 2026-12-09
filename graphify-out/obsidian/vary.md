---
source_file: "bench/freeform_trial.h"
type: "code"
community: "Community 332"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_332
---

# vary

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.h]] · [bench/freeform_trial.h:31](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.h:31)

```cpp
  // How much the second derivatives of half the squared distance (ss, st and tt) can differ between
  // two places of the piece, for a point on the piece itself. What a point farther off adds is
  // worked out for each point. `loss`: what rounding does to that, times the distance.
  float vary[3];
```
<!-- context:end -->

## Connections
- [[Piece_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_332