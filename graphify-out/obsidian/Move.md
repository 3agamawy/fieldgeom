---
source_file: "include/fieldgeom/sweep/sweep.h"
type: "code"
community: "Community 14"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_14
---

# Move

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::Move` · in [[sweep.h]] · [include/fieldgeom/sweep/sweep.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/sweep/sweep.h:30)

```cpp
// One straight move: where the tip of the tool is at its start and at its end. The axis of the
// tool is +z of the frame the moves are given in, all along the move.
struct Move {
  Vec3 from;
  Vec3 to;
  friend constexpr bool operator==(const Move&, const Move&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-moves()]] - `references` [EXTRACTED]
- [[Swept]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[from_2]] - `defines` [EXTRACTED]
- [[sweep.h]] - `contains` [EXTRACTED]
- [[to_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_14