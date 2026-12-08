---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 29"
location: "L69"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_29
---

# PoseScore

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::PoseScore` · in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:69](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:69)

```cpp
// What one pose says.
struct PoseScore {
  Score known;         // at_least: of the balls that are not left to the reference
  float open = kFar;   // of those that are
  float vague = kFar;  // the part of at_least that comes from balls without an answer
};
```
<!-- context:end -->

## Connections
- [[Score]] - `references` [EXTRACTED]
- [[add_pose()]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[full_score()]] - `references` [EXTRACTED]
- [[is_open()]] - `references` [EXTRACTED]
- [[known_2]] - `defines` [EXTRACTED]
- [[open_4]] - `defines` [EXTRACTED]
- [[score_solid()]] - `references` [EXTRACTED]
- [[vague]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_29