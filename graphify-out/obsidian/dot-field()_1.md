---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 44"
location: "L65"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_44
---

# .field()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Scene::field` · in [[scene.h]] · [include/fieldgeom/api/scene.h:65](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:65)

```cpp
  // What to ask about distances. The engine's jobs ask program first where that is quicker.
  const std::shared_ptr<const compile::Program>& field() const {
    return exact != nullptr ? exact : program;
  }
```
<!-- context:end -->

## Connections
- [[dot-Chosen()]] - `calls` [INFERRED]
- [[dot-run()_7]] - `calls` [INFERRED]
- [[Program]] - `references` [EXTRACTED]
- [[Scene]] - `method` [EXTRACTED]
- [[main()_4]] - `calls` [INFERRED]
- [[probe()_1]] - `calls` [INFERRED]
- [[shared_ptr_18]] - `references` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_44