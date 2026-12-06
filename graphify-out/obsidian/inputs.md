---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Community 111"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# inputs

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature.h]] · [include/fieldgeom/graph/feature.h:77](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:77)

```cpp
  std::vector<NodeId> makers;   // the nodes it owns: what makes its geometry
  std::vector<FaceName> faces;  // its named faces
  std::vector<FaceRef> inputs;  // the faces of other features it was placed on
```
<!-- context:end -->

## Connections
- [[Feature]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111