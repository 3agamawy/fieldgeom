---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 36"
location: "L143"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_36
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
- [[name_15]] - `defines` [EXTRACTED]
- [[shells_1]] - `defines` [EXTRACTED]
- [[source_8]] - `defines` [EXTRACTED]
- [[string_34]] - `references` [EXTRACTED]
- [[vector_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_36