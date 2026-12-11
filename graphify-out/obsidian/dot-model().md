---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 348"
location: "L69"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_348
---

# .model()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignFaces::model` · in [[scene.h]] · [include/fieldgeom/api/scene.h:69](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:69)

```cpp
  // The same faces with their edges and corners, for whoever describes one of them. Face number f
  // of it is face number f of the solid in get(), which says where each came from (Leaf::from).
  // Null: there are none.
  std::shared_ptr<const brep::Model> model() const;
```
<!-- context:end -->

## Connections
- [[After the eleven the sizes of a design under a click (2026-12-11)]] - `references` [INFERRED]
- [[DesignFaces]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_348