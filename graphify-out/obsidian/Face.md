---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "B-rep Topology Types"
location: "L121"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# Face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Face` · in [[model.h]] · [include/fieldgeom/brep/model.h:121](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:121)

```cpp
struct Face {
  std::uint32_t surface = kNoIndex;
  bool same_sense = true;
  std::vector<Loop> loops;
  bool complete = true;  // false: part of its boundary could not be read
  std::string name;
  SourceRef source;
};
```
<!-- context:end -->

## Connections
- [[dot-bound_only()]] - `references` [EXTRACTED]
- [[dot-corners()]] - `references` [EXTRACTED]
- [[dot-read_loops()]] - `references` [EXTRACTED]
- [[Loop]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[Readerbound()]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[complete_1]] - `defines` [EXTRACTED]
- [[face_box()]] - `references` [EXTRACTED]
- [[is_exact()_1]] - `references` [EXTRACTED]
- [[loops]] - `defines` [EXTRACTED]
- [[model.h]] - `contains` [EXTRACTED]
- [[name_9]] - `defines` [EXTRACTED]
- [[planar_area()]] - `references` [EXTRACTED]
- [[same_sense]] - `defines` [EXTRACTED]
- [[source_2]] - `defines` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]
- [[surface_3]] - `defines` [EXTRACTED]
- [[to_boundary()]] - `references` [EXTRACTED]
- [[uint32_t_9]] - `references` [EXTRACTED]
- [[vector_12]] - `references` [EXTRACTED]
- [[winding()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types