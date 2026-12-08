---
source_file: "include/fieldgeom/boundary/table.h"
type: "code"
community: "Community 114"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_114
---

# solid

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.h]] · [include/fieldgeom/boundary/table.h:28](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/boundary/table.h:28)

```cpp
  std::shared_ptr<const compile::Program> program;  // the design as one solid. Null: no table
  std::shared_ptr<const brep::Model> model;         // its faces, edges and corners
  std::shared_ptr<const brep::FaceSet> solid;       // the same, prepared for distances
```
<!-- context:end -->

## Connections
- [[Table]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_114