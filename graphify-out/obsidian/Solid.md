---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "B-rep Topology Types"
location: "L143"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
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
- [[name_12]] - `defines` [EXTRACTED]
- [[shells_1]] - `defines` [EXTRACTED]
- [[source_7]] - `defines` [EXTRACTED]
- [[string_11]] - `references` [EXTRACTED]
- [[vector_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types