---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 29"
location: "L199"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_29
---

# nearer()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:199](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:199)

```cpp
// Puts b into a. The order does not matter: the least clearance wins, then the first pose.
FG_HD bool nearer(const Score& a, const Score& b) {
  return a.clearance < b.clearance || (a.clearance == b.clearance && a.pose < b.pose);
}
```
<!-- context:end -->

## Connections
- [[FG_HD_3]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[merge()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_29