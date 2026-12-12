---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L175"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# size_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:175](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:175)

```cpp
FG_HD int size_of(std::uint32_t head) {
  switch (head & 15U) {
    case kLine:
      return 11;
    case kCircle:
      return (((head >> 4) & kArcMask) != 0U) ? 23 : 11;
    default:
      return 6;  // Point, Redo, Dark
  }
}
```
<!-- context:end -->

## Connections
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[evaluate()_5]] - `calls` [EXTRACTED]
- [[uint32_t_109]] - `references` [EXTRACTED]
- [[vote()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86