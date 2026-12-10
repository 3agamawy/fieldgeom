---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 209"
location: "L89"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_209
---

# Why

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Why` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:89](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:89)

```cpp
// Why a point is left to the reference.
enum Why : std::uint32_t {
  kOutsideCube = 0,
  kNoList,      // its brick has none
  kNothing,     // nothing in the list answers
  kDarkNear,    // a face that is not evaluated is about as near as the nearest one
  kBoxNear,     // something float32 cannot answer is
  kTrimUnsure,  // whether the foot on a face is inside the face cannot be told, and the face is
                // near
  kNoSide,      // the nearest things do not agree on the side
  kTogether,    // several solids are near, and together they do not settle it (brick_scene.h)
  kWhys
};
```
<!-- context:end -->

## Connections
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[kBoxNear]] - `case_of` [EXTRACTED]
- [[kDarkNear]] - `case_of` [EXTRACTED]
- [[kNoList]] - `case_of` [EXTRACTED]
- [[kNoSide]] - `case_of` [EXTRACTED]
- [[kNothing]] - `case_of` [EXTRACTED]
- [[kOutsideCube]] - `case_of` [EXTRACTED]
- [[kTogether]] - `case_of` [EXTRACTED]
- [[kTrimUnsure]] - `case_of` [EXTRACTED]
- [[kWhys]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_209