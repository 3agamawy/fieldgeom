---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 190"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# Document::now()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::now` · in [[document.cpp]] · [src/api/document.cpp:63](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:63)

```cpp
Document::Now Document::now() const {
  const std::lock_guard<std::mutex> lock(mutex_);
  return {scenes_[history_.at()], state_};
}
```
<!-- context:end -->

## Connections
- [[Now]] - `references` [EXTRACTED]
- [[document.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190