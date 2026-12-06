---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "B-spline Forms"
location: "L127"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-spline_Forms
---

# Face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Face` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:127](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:127)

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
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[complete_3]] - `defines` [EXTRACTED]
- [[face_box()]] - `references` [EXTRACTED]
- [[holds_apex()]] - `references` [EXTRACTED]
- [[is_exact()_1]] - `references` [EXTRACTED]
- [[loops_2]] - `defines` [EXTRACTED]
- [[name_20]] - `defines` [EXTRACTED]
- [[planar_area()]] - `references` [EXTRACTED]
- [[same_sense_2]] - `defines` [EXTRACTED]
- [[source_7]] - `defines` [EXTRACTED]
- [[string_45]] - `references` [EXTRACTED]
- [[surface_8]] - `defines` [EXTRACTED]
- [[to_boundary()]] - `references` [EXTRACTED]
- [[uint32_t_30]] - `references` [EXTRACTED]
- [[vector_47]] - `references` [EXTRACTED]
- [[winding()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-spline_Forms