---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 203"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_203
---

# kPatch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:59)

```cpp
  kRedo,  // a box with something in it that float32 cannot answer: near it the point is redone
  kDark,  // a box around a face that nobody can evaluate: near it nothing is known
  kPatch  // a part of a freeform face (brick_patch.h)
};
```
<!-- context:end -->

## Connections
- [[Kind_3]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_203