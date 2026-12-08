---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# PoseScore

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PoseScore` · in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:111](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:111)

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
- [[Saved]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[add_pose()]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[full_score()]] - `references` [EXTRACTED]
- [[is_open()]] - `references` [EXTRACTED]
- [[known_1]] - `defines` [EXTRACTED]
- [[look_closer()]] - `references` [EXTRACTED]
- [[needs_look()]] - `references` [EXTRACTED]
- [[open_1]] - `defines` [EXTRACTED]
- [[post()_1]] - `references` [EXTRACTED]
- [[score_solid()]] - `references` [EXTRACTED]
- [[vague]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111