---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 239"
location: "L103"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_239
---

# nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:103](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:103)

```cpp
  // The hierarchy over `trim`, for a face with many edges. Empty: the edges are gone through one
  // by one. nodes[0] is the root, and `order` holds positions in `trim`.
  std::vector<Node> nodes;
```
<!-- context:end -->

## Connections
- [[PFace]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_239