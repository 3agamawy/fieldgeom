---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 131"
location: "L183"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# Solid

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Solid` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:183](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:183)

```cpp
struct Solid {
  std::vector<Shell> shells;  // the outer shell first
  std::string name;
  SourceRef source;
};
```
<!-- context:end -->

## Connections
- [[Model]] - `references` [EXTRACTED]
- [[Shell]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[brepmodel.h]] - `contains` [EXTRACTED]
- [[name_11]] - `defines` [EXTRACTED]
- [[shells_1]] - `defines` [EXTRACTED]
- [[source_2]] - `defines` [EXTRACTED]
- [[string_16]] - `references` [EXTRACTED]
- [[vector_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131