---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L285"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# size_of_face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:285](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:285)

```cpp
FG_HD int size_of_face(std::uint32_t kind) {
  switch (kind) {
    case kPlane:
      return 4;
    case kCylinder:
      return 9;
    case kSphere:
      return 6;
    case kCone:
      return 13;
    default:
      return 11;
  }
}
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[evaluate()_2]] - `calls` [EXTRACTED]
- [[uint32_t_51]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86