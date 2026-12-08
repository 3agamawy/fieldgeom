---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 29"
location: "L247"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_29
---

# Stand

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Stand` · in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:247](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:247)

```cpp
// A solid in its place, for the reference: `at` is its own frame in the world.
struct Stand {
  const FaceSet* set = nullptr;
  Frame3 at;
};
```
<!-- context:end -->

## Connections
- [[FaceSet_10]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Standing]] - `references` [EXTRACTED]
- [[ask()_1]] - `references` [EXTRACTED]
- [[at_9]] - `defines` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[score()_1]] - `references` [EXTRACTED]
- [[set_2]] - `defines` [EXTRACTED]
- [[settle()_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_29