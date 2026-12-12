---
source_file: "include/fieldgeom/api/document.h"
type: "code"
community: "Community 190"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# Now

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::now` · in [[document.h]] · [include/fieldgeom/api/document.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/document.h:63)

```cpp
  // The scene and the state number of one moment, for whoever stamps a result with both.
  struct Now {
    std::shared_ptr<const Scene> scene;
    std::uint64_t state = 0;
  };
```
<!-- context:end -->

## Connections
- [[Document]] - `method` [EXTRACTED]
- [[Documentnow()]] - `references` [EXTRACTED]
- [[Scene_17]] - `references` [EXTRACTED]
- [[scene_16]] - `defines` [EXTRACTED]
- [[shared_ptr_21]] - `references` [EXTRACTED]
- [[state_8]] - `defines` [EXTRACTED]
- [[uint64_t_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190