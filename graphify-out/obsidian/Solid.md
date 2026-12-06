---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 33"
location: "L143"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_33
---

# Solid

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Solid` · in [[model.h]] · [include/fieldgeom/brep/model.h:143](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:143)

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
- [[model.h]] - `contains` [EXTRACTED]
- [[name_17]] - `defines` [EXTRACTED]
- [[shells_1]] - `defines` [EXTRACTED]
- [[source_9]] - `defines` [EXTRACTED]
- [[string_28]] - `references` [EXTRACTED]
- [[vector_29]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_33