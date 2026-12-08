---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 21"
location: "L162"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_21
---

# Solid

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Solid` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:162](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:162)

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
- [[name_21]] - `defines` [EXTRACTED]
- [[shells_2]] - `defines` [EXTRACTED]
- [[source_7]] - `defines` [EXTRACTED]
- [[string_39]] - `references` [EXTRACTED]
- [[vector_40]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_21