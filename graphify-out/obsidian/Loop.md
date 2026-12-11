---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 131"
location: "L162"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# Loop

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Loop` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:162](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:162)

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
- [[uint32_t_13]] - `references` [EXTRACTED]
- [[vector_19]] - `references` [EXTRACTED]
- [[vertex_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131