---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 203"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_203
---

# Kind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Kind` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:48)

```cpp
enum Kind : std::uint32_t {
  kPlane = 1,
  kCylinder,
  kSphere,
  kCone,
  kTorus,
  kLine,
  kCircle,
  kPoint,
  kRedo,  // a box with something in it that float32 cannot answer: near it the point is redone
  kDark,  // a box around a face that nobody can evaluate: near it nothing is known
  kPatch  // a part of a freeform face (brick_patch.h)
};
```
<!-- context:end -->

## Connections
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[kCircle]] - `case_of` [EXTRACTED]
- [[kCone]] - `case_of` [EXTRACTED]
- [[kCylinder]] - `case_of` [EXTRACTED]
- [[kDark]] - `case_of` [EXTRACTED]
- [[kLine_1]] - `case_of` [EXTRACTED]
- [[kPatch]] - `case_of` [EXTRACTED]
- [[kPlane]] - `case_of` [EXTRACTED]
- [[kPoint]] - `case_of` [EXTRACTED]
- [[kRedo]] - `case_of` [EXTRACTED]
- [[kSphere]] - `case_of` [EXTRACTED]
- [[kTorus]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_203