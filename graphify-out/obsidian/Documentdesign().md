---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 190"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# Document::design()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::design` · in [[document.cpp]] · [src/api/document.cpp:88](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:88)

```cpp
bool Document::design() const {
  const std::lock_guard<std::mutex> lock(mutex_);
  return scenes_[0] != nullptr && scenes_[0]->faces != nullptr;
}
```
<!-- context:end -->

## Connections
- [[Document]] - `method` [EXTRACTED]
- [[document.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190