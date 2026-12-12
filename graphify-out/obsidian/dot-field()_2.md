---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 183"
location: "L110"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_183
---

# .field()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Scene::field` · in [[scene.h]] · [include/fieldgeom/api/scene.h:110](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:110)

```cpp
  // What to ask about distances. The engine's jobs ask program first where that is quicker.
  std::shared_ptr<const compile::Program> field() const {
    const std::shared_ptr<const compile::Program> e = exact();
    return e != nullptr && faces->whole() ? e : program;
  }
```
<!-- context:end -->

## Connections
- [[dot-exact()_1]] - `calls` [EXTRACTED]
- [[dot-get()_1]] - `calls` [INFERRED]
- [[dot-pick()]] - `calls` [INFERRED]
- [[dot-probe()_5]] - `calls` [INFERRED]
- [[dot-run()_14]] - `calls` [INFERRED]
- [[dot-whole()]] - `calls` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Scene]] - `method` [EXTRACTED]
- [[asked_of()]] - `calls` [INFERRED]
- [[gaps_of()]] - `calls` [INFERRED]
- [[probe()_1]] - `calls` [INFERRED]
- [[shared_ptr_19]] - `references` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_183