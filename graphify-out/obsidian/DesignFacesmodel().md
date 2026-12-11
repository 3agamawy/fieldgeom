---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 183"
location: "L323"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_183
---

# DesignFaces::model()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DesignFaces::model` · in [[scene.cpp]] · [src/api/scene.cpp:323](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:323)

```cpp
std::shared_ptr<const brep::Model> DesignFaces::model() const {
  get();
  const std::lock_guard<std::mutex> lock(mutex_);
  return model_;
}
```
<!-- context:end -->

## Connections
- [[dot-get()_2]] - `calls` [EXTRACTED]
- [[DesignFaces]] - `method` [EXTRACTED]
- [[Model_18]] - `references` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_183