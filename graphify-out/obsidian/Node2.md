---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 188"
location: "L159"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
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
- [[band]] - `defines` [EXTRACTED]
- [[child_1]] - `defines` [EXTRACTED]
- [[count_5]] - `defines` [EXTRACTED]
- [[first_2]] - `defines` [EXTRACTED]
- [[hi_4]] - `defines` [EXTRACTED]
- [[lo_4]] - `defines` [EXTRACTED]
- [[uint32_t_65]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188