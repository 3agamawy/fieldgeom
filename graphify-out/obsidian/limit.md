---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 160"
location: "L136"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_160
---

# limit

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:136](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:136)

```cpp
  float own;     // what float32 may move q along the surface
  float wide;    // all feet of the cell are this near to q
  float limit;   // no piece of the boundary farther from q than this counts
```
<!-- context:end -->

## Connections
- [[FaceSum]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_160