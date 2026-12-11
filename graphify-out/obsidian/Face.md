---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 131"
location: "L167"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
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
- [[complete]] - `defines` [EXTRACTED]
- [[loops_1]] - `defines` [EXTRACTED]
- [[name_10]] - `defines` [EXTRACTED]
- [[same_sense_1]] - `defines` [EXTRACTED]
- [[source]] - `defines` [EXTRACTED]
- [[string_16]] - `references` [EXTRACTED]
- [[surface_7]] - `defines` [EXTRACTED]
- [[uint32_t_13]] - `references` [EXTRACTED]
- [[vector_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131