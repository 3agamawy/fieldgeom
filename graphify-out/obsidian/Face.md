---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 33"
location: "L127"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_33
---

# Face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Face` · in [[model.h]] · [include/fieldgeom/brep/model.h:127](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:127)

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
- [[Named]] - `references` [EXTRACTED]
- [[Readerbound()]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[complete_1]] - `defines` [EXTRACTED]
- [[face_box()]] - `references` [EXTRACTED]
- [[holds_apex()]] - `references` [EXTRACTED]
- [[is_exact()]] - `references` [EXTRACTED]
- [[loops]] - `defines` [EXTRACTED]
- [[model.h]] - `contains` [EXTRACTED]
- [[name_16]] - `defines` [EXTRACTED]
- [[planar_area()]] - `references` [EXTRACTED]
- [[same_sense_1]] - `defines` [EXTRACTED]
- [[source_7]] - `defines` [EXTRACTED]
- [[string_28]] - `references` [EXTRACTED]
- [[surface_7]] - `defines` [EXTRACTED]
- [[to_boundary()]] - `references` [EXTRACTED]
- [[uint32_t_17]] - `references` [EXTRACTED]
- [[vector_29]] - `references` [EXTRACTED]
- [[winding()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_33