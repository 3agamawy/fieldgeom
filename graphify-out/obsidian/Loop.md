---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 21"
location: "L141"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_21
---

# Loop

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Loop` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:141](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:141)

```cpp
// A loop is either a cycle of edges or, when `coedges` is empty, a single vertex (the pole of a
// sphere, the apex of a cone).
struct Loop {
  std::vector<CoEdge> coedges;
  std::uint32_t vertex = kNoIndex;
};
```
<!-- context:end -->

## Connections
- [[CoEdge]] - `references` [EXTRACTED]
- [[Face]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[coedges_1]] - `defines` [EXTRACTED]
- [[loop_points()]] - `references` [EXTRACTED]
- [[same_cycle()]] - `references` [EXTRACTED]
- [[uint32_t_29]] - `references` [EXTRACTED]
- [[vector_40]] - `references` [EXTRACTED]
- [[vertex_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_21