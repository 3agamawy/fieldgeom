---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 378"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_378
---

# Document::Document()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::Document` · in [[document.cpp]] · [src/api/document.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:49)

```cpp
Document::Document(std::shared_ptr<const Scene> scene) : history_(shape_of(scene)) {
  scenes_.push_back(std::move(scene));
  books_.push_back({});
}
```
<!-- context:end -->

## Connections
- [[Scene_28]] - `references` [EXTRACTED]
- [[document.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_42]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_378