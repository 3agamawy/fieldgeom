---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 240"
location: "L87"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# edge_gap

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:87](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:87)

```cpp
  // Per Model::edges: the largest gap measured along the edge, between its curve and the surfaces
  // of the faces that use it, and between the ends of its curve and its vertices. Infinite when a
  // use of it could not be measured. 0 for an edge no checked solid uses.
  std::vector<double> edge_gap;
```
<!-- context:end -->

## Connections
- [[ModelCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240