---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 378"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_378
---

# Document::scene()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::scene` · in [[document.cpp]] · [src/api/document.cpp:58](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:58)

```cpp
std::shared_ptr<const Scene> Document::scene() const {
  const std::lock_guard<std::mutex> lock(mutex_);
  return scenes_[history_.at()];
}
```
<!-- context:end -->

## Connections
- [[dot-at()_6]] - `calls` [INFERRED]
- [[Document]] - `method` [EXTRACTED]
- [[Scene_28]] - `references` [EXTRACTED]
- [[document.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_42]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_378