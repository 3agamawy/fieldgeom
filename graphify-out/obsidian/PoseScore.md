---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 104"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# PoseScore

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::PoseScore` · in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:64](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:64)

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
- [[is_open()]] - `references` [EXTRACTED]
- [[known_1]] - `defines` [EXTRACTED]
- [[open_1]] - `defines` [EXTRACTED]
- [[vague]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104