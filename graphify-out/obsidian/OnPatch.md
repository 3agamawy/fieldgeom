---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 381"
location: "L216"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_381
---

# OnPatch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::OnPatch` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:216](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:216)

```cpp
  // A place of a part of a freeform face, nearer than `reach` to the centre of a child and about
  // the nearest. A little nearer is not worth a longer search. Without one, far is `reach`.
  struct OnPatch {
    float far;
    P<float> x;
  };
```
<!-- context:end -->

## Connections
- [[Batch]] - `contains` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[far_2]] - `defines` [EXTRACTED]
- [[x_19]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_381