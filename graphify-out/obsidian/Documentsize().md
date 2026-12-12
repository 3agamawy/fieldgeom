---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 267"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_267
---

# Document::size()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::size` · in [[document.cpp]] · [src/api/document.cpp:78](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:78)

```cpp
std::size_t Document::size() const {
  const std::lock_guard<std::mutex> lock(mutex_);
  return history_.size();
}
```
<!-- context:end -->

## Connections
- [[dot-size()_3]] - `calls` [INFERRED]
- [[Document]] - `method` [EXTRACTED]
- [[document.cpp]] - `contains` [EXTRACTED]
- [[size_t_39]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_267