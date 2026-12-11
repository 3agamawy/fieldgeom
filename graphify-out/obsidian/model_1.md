---
source_file: "apps/fg/model.h"
type: "code"
community: "Community 166"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_166
---

# Model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::cli::Model` · in [[fgmodel.h]] · [apps/fg/model.h:26](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/model.h:26)

```cpp
struct Model {
  std::shared_ptr<const api::Scene> scene;  // null: not loaded, and `err` says why
  std::vector<std::string> edits;           // what was set, one line each
};
```
<!-- context:end -->

## Connections
- [[Scene_11]] - `references` [EXTRACTED]
- [[edits]] - `defines` [EXTRACTED]
- [[fgmodel.h]] - `contains` [EXTRACTED]
- [[scene_12]] - `defines` [EXTRACTED]
- [[shared_ptr_11]] - `references` [EXTRACTED]
- [[string_32]] - `references` [EXTRACTED]
- [[vector_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_166