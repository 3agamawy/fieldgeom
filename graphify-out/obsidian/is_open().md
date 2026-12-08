---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L201"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# is_open()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:201](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:201)

```cpp
FG_HD bool is_open(const PoseScore& o) { return o.open < o.known.clearance; }
```
<!-- context:end -->

## Connections
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[PoseScore]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[full_score()]] - `calls` [EXTRACTED]
- [[post()_1]] - `calls` [INFERRED]
- [[score()]] - `calls` [INFERRED]
- [[score_poses()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_111