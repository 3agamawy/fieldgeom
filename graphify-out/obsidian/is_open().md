---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L346"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# is_open()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:346](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:346)

```cpp
// Turns what a pose says into what it adds to its run. True: it belongs on the open list. `listed`
// says that there is room on it.
FG_HD bool is_open(const PoseScore& o) { return o.open < o.known.clearance; }
```
<!-- context:end -->

## Connections
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[PoseScore]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[full_score()]] - `calls` [EXTRACTED]
- [[score()]] - `calls` [INFERRED]
- [[score_poses()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_111