---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 96"
location: "L153"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_96
---

# Node

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::Node` · in [[patch.h]] · [include/fieldgeom/brep/patch.h:153](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:153)

```cpp
  struct Node {
    Box3 box;
    std::uint32_t child[2] = {kNoIndex, kNoIndex};
    std::uint32_t first = 0;
    std::uint32_t count = 0;
  };
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[PatchFace]] - `contains` [EXTRACTED]
- [[box_23]] - `defines` [EXTRACTED]
- [[child_9]] - `defines` [EXTRACTED]
- [[count_20]] - `defines` [EXTRACTED]
- [[first_17]] - `defines` [EXTRACTED]
- [[uint32_t_114]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_96