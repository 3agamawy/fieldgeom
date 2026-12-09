---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 56"
location: "L159"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# Node2

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::Node2` · in [[patch.h]] · [include/fieldgeom/brep/patch.h:159](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:159)

```cpp
  struct Node2 {
    double lo[2];
    double hi[2];
    double band = 0.0;  // the widest of the sides below it
    std::uint32_t child[2] = {kNoIndex, kNoIndex};
    std::uint32_t first = 0;
    std::uint32_t count = 0;
  };
```
<!-- context:end -->

## Connections
- [[PatchFace]] - `contains` [EXTRACTED]
- [[band_3]] - `defines` [EXTRACTED]
- [[child_6]] - `defines` [EXTRACTED]
- [[count_12]] - `defines` [EXTRACTED]
- [[first_9]] - `defines` [EXTRACTED]
- [[hi_21]] - `defines` [EXTRACTED]
- [[lo_22]] - `defines` [EXTRACTED]
- [[uint32_t_69]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56