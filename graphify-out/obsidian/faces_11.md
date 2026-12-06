---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Web Stack Licences"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# faces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature.h]] · [include/fieldgeom/graph/feature.h:76](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:76)

```cpp
  std::string kind;             // a kind of the catalogue below: "hole"
  std::vector<NodeId> makers;   // the nodes it owns: what makes its geometry
  std::vector<FaceName> faces;  // its named faces
```
<!-- context:end -->

## Connections
- [[Feature]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Web_Stack_Licences