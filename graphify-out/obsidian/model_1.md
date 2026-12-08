---
source_file: "apps/fg/model.h"
type: "code"
community: "Community 166"
location: "L18"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_166
---

# Model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::cli::Model` · in [[fgmodel.h]] · [apps/fg/model.h:18](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/model.h:18)

```cpp
struct Model {
  std::shared_ptr<const api::Scene> scene;  // null: not loaded, and `err` says why
  std::vector<std::string> edits;           // what was set, one line each
};
```
<!-- context:end -->

## Connections
- [[Scene_10]] - `references` [EXTRACTED]
- [[edits]] - `defines` [EXTRACTED]
- [[fgmodel.h]] - `contains` [EXTRACTED]
- [[scene_11]] - `defines` [EXTRACTED]
- [[shared_ptr_13]] - `references` [EXTRACTED]
- [[string_29]] - `references` [EXTRACTED]
- [[vector_33]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_166