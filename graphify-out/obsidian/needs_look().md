---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L224"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# needs_look()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:224](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:224)

```cpp
FG_HD bool needs_look(const PoseScore& o, const Later& l) { return l.floor < o.known.clearance; }
```
<!-- context:end -->

## Connections
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[Later]] - `references` [EXTRACTED]
- [[PoseScore]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[full_score()]] - `calls` [EXTRACTED]
- [[score_pose()]] - `calls` [EXTRACTED]
- [[score_poses()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_111