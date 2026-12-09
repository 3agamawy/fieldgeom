---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 232"
location: "L324"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_232
---

# DesignFaces::failed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignFaces::failed` · in [[scene.cpp]] · [src/api/scene.cpp:324](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:324)

```cpp
std::string DesignFaces::failed() const {
  const std::lock_guard<std::mutex> lock(mutex_);
  return tried_ && made_ == nullptr ? why_ : "";
}
```
<!-- context:end -->

## Connections
- [[DesignFaces]] - `method` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]
- [[string_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_232