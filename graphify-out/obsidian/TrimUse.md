---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 151"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# TrimUse

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::TrimUse` · in [[face_set_data.h]] · [src/brep/face_set_data.h:75](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:75)

```cpp
// One use of an edge by a loop of a face.
struct TrimUse {
  std::uint32_t edge = kNoIndex;
  bool along = true;  // the loop runs the edge in the direction of its stretch
};
```
<!-- context:end -->

## Connections
- [[dot-inner_uses()]] - `references` [EXTRACTED]
- [[dot-read_loops()]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[along_1]] - `defines` [EXTRACTED]
- [[edge_6]] - `defines` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[uint32_t_110]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151