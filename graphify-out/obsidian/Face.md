---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 21"
location: "L146"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_21
---

# Face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Face` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:146](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:146)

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
- [[complete]] - `defines` [EXTRACTED]
- [[loops_1]] - `defines` [EXTRACTED]
- [[name_15]] - `defines` [EXTRACTED]
- [[same_sense_1]] - `defines` [EXTRACTED]
- [[source_3]] - `defines` [EXTRACTED]
- [[string_30]] - `references` [EXTRACTED]
- [[surface_7]] - `defines` [EXTRACTED]
- [[uint32_t_17]] - `references` [EXTRACTED]
- [[vector_28]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_21