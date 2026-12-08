---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 29"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_29
---

# Open

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Open` · in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:61](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:61)

```cpp
// A pose with a ball that only the reference can answer and that may be the nearest one.
struct Open {
  std::uint32_t pose;
  float floor;            // no such ball of the pose has less clearance
  std::uint32_t gouging;  // how the pose is counted so far, as in Score
  std::uint32_t unsure;
};
```
<!-- context:end -->

## Connections
- [[dot-score()_1]] - `references` [EXTRACTED]
- [[Board]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[ask()_1]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[floor]] - `defines` [EXTRACTED]
- [[gouging_1]] - `defines` [EXTRACTED]
- [[pose_1]] - `defines` [EXTRACTED]
- [[score()]] - `references` [EXTRACTED]
- [[settle()_1]] - `references` [EXTRACTED]
- [[uint32_t_41]] - `references` [EXTRACTED]
- [[unsure_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_29