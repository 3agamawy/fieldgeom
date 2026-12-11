---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 131"
location: "L155"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# CoEdge

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::CoEdge` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:155](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:155)

```cpp
// One use of an edge by a loop.
struct CoEdge {
  std::uint32_t edge = kNoIndex;
  bool reversed = false;  // the loop runs the edge from v1 to v0
};
```
<!-- context:end -->

## Connections
- [[Loop]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[edge_5]] - `defines` [EXTRACTED]
- [[reversed_1]] - `defines` [EXTRACTED]
- [[uint32_t_13]] - `references` [EXTRACTED]
- [[valid()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131