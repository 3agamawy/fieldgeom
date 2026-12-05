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
- [[Loop]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[Readerbound()]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[complete_1]] - `defines` [EXTRACTED]
- [[is_exact()_1]] - `references` [EXTRACTED]
- [[loops]] - `defines` [EXTRACTED]
- [[model.h]] - `contains` [EXTRACTED]
- [[name_7]] - `defines` [EXTRACTED]
- [[planar_area()]] - `references` [EXTRACTED]
- [[same_sense]] - `defines` [EXTRACTED]
- [[source_1]] - `defines` [EXTRACTED]
- [[string_6]] - `references` [EXTRACTED]
- [[surface_1]] - `defines` [EXTRACTED]
- [[uint32_t_4]] - `references` [EXTRACTED]
- [[vector_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types