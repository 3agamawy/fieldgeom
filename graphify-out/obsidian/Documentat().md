---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 267"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_267
---

# Document::at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::at` · in [[document.cpp]] · [src/api/document.cpp:73](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:73)

```cpp
std::size_t Document::at() const {
  const std::lock_guard<std::mutex> lock(mutex_);
  return history_.at();
}
```
<!-- context:end -->

## Connections
- [[dot-at()_6]] - `calls` [INFERRED]
- [[Document]] - `method` [EXTRACTED]
- [[document.cpp]] - `contains` [EXTRACTED]
- [[size_t_40]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_267