---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 208"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_208
---

# Flag

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Flag` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:63)

```cpp
enum Flag : std::uint32_t {
  kDirect = 1,    // the axis is close: subtract the radius directly
  kArcMinor = 2,  // Circle: an arc of less than half a turn
  kArcHalf = 4,   // half a turn
  kArcMajor = 6,  // more
  kArcMask = 6,
  kPastStart = 8,
  kPastEnd = 16,
  kLoose = 32
};
```
<!-- context:end -->

## Connections
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[kArcHalf]] - `case_of` [EXTRACTED]
- [[kArcMajor]] - `case_of` [EXTRACTED]
- [[kArcMask]] - `case_of` [EXTRACTED]
- [[kArcMinor]] - `case_of` [EXTRACTED]
- [[kDirect]] - `case_of` [EXTRACTED]
- [[kLoose]] - `case_of` [EXTRACTED]
- [[kPastEnd]] - `case_of` [EXTRACTED]
- [[kPastStart]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_208