---
source_file: "include/fieldgeom/core/own_frame.h"
type: "code"
community: "Community 155"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# OwnVectors

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::OwnVectors` · in [[own_frame.h]] · [include/fieldgeom/core/own_frame.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/own_frame.h:30)

```cpp
struct OwnVectors {
  Vec3 origin;
  double reach = 1.0;             // how far the part goes from there, about
  std::vector<Pointer> pointers;  // from what belongs to the shape
  std::vector<Vec3> spare;        // from how the file describes it: unit vectors
};
```
<!-- context:end -->

## Connections
- [[Pointer]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[collect()_1]] - `references` [EXTRACTED]
- [[origin_1]] - `defines` [EXTRACTED]
- [[own_frame()]] - `references` [EXTRACTED]
- [[own_frame.h]] - `contains` [EXTRACTED]
- [[pointers]] - `defines` [EXTRACTED]
- [[pointers_of()]] - `references` [EXTRACTED]
- [[reach_1]] - `defines` [EXTRACTED]
- [[set_origin()]] - `references` [EXTRACTED]
- [[smallest_group()]] - `references` [EXTRACTED]
- [[spare]] - `defines` [EXTRACTED]
- [[vector_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155