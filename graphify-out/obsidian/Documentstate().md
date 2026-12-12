---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 190"
location: "L68"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# Document::state()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::state` · in [[document.cpp]] · [src/api/document.cpp:68](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:68)

```cpp
std::uint64_t Document::state() const {
  const std::lock_guard<std::mutex> lock(mutex_);
  return state_;
}
```
<!-- context:end -->

## Connections
- [[Document]] - `method` [EXTRACTED]
- [[document.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190