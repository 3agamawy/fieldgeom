---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 183"
location: "L338"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_183
---

# DesignFaces::asked()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignFaces::asked` · in [[scene.cpp]] · [src/api/scene.cpp:338](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:338)

```cpp
bool DesignFaces::asked() const {
  const std::lock_guard<std::mutex> lock(mutex_);
  return tried_;
}
```
<!-- context:end -->

## Connections
- [[DesignFaces]] - `method` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_183