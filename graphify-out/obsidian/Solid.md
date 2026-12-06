---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 11"
location: "L143"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# Solid

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Solid` · in [[brepmodel.h]] · [include/fieldgeom/brep/model.h:143](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:143)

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
- [[name_4]] - `defines` [EXTRACTED]
- [[shells]] - `defines` [EXTRACTED]
- [[source_4]] - `defines` [EXTRACTED]
- [[string_3]] - `references` [EXTRACTED]
- [[vector_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11