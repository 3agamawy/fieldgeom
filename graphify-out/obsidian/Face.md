---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 21"
location: "L167"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_21
---

# Face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Face` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:167](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:167)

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
- [[SourceRef]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[complete_2]] - `defines` [EXTRACTED]
- [[loops_2]] - `defines` [EXTRACTED]
- [[name_20]] - `defines` [EXTRACTED]
- [[same_sense_2]] - `defines` [EXTRACTED]
- [[source_4]] - `defines` [EXTRACTED]
- [[string_39]] - `references` [EXTRACTED]
- [[surface_13]] - `defines` [EXTRACTED]
- [[uint32_t_37]] - `references` [EXTRACTED]
- [[vector_51]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_21