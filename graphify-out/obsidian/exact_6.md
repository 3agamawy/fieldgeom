---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 44"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_44
---

# exact

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.h]] · [include/fieldgeom/api/scene.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:63)

```cpp
  // A shape file only: the same part as one solid with exact distances
  // (fieldgeom/boundary/table.h). Null when its faces could not be worked out: scene.no_faces in
  // the diagnostics says why.
  std::shared_ptr<const compile::Program> exact;
```
<!-- context:end -->

## Connections
- [[Scene]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_44