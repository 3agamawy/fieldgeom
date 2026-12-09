---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 329"
location: "L98"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_329
---

# .exact()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Scene::exact` · in [[scene.h]] · [include/fieldgeom/api/scene.h:98](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:98)

```cpp
  // The same part as one solid with exact distances, for a shape file. The first call works out its
  // faces, which can take a second. Null: there are none, and no_faces() says why. A few places of
  // it can be left open (DesignFaces::whole), and there program knows more.
  std::shared_ptr<const compile::Program> exact() const {
    return faces != nullptr ? faces->get() : nullptr;
  }
```
<!-- context:end -->

## Connections
- [[dot-eval()]] - `calls` [INFERRED]
- [[dot-field()_1]] - `calls` [EXTRACTED]
- [[dot-get()_2]] - `calls` [EXTRACTED]
- [[dot-place()]] - `calls` [INFERRED]
- [[Program]] - `references` [EXTRACTED]
- [[Scene]] - `method` [EXTRACTED]
- [[shared_ptr_28]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_329