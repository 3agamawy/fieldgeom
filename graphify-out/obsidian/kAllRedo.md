---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 226"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_226
---

# kAllRedo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:78](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:78)

```cpp
// What a brick says about the sign. Open: the surface may pass through it.
// AllRedo: the brick has no list, `first` is the reason and `count` the level of the octree.
enum Side : std::uint32_t { kOpen = 0, kOutside = 1, kInside = 2, kAllRedo = 3 };
```
<!-- context:end -->

## Connections
- [[Side_3]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_226