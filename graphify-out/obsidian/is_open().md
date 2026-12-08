---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 29"
location: "L214"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_29
---

# is_open()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:214](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:214)

```cpp
// Turns what a pose says into what it adds to its run. True: it belongs on the open list. `listed`
// says that there is room on it.
FG_HD bool is_open(const PoseScore& o) { return o.open < o.known.clearance; }
```
<!-- context:end -->

## Connections
- [[FG_HD_3]] - `references` [EXTRACTED]
- [[PoseScore]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[full_score()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_29