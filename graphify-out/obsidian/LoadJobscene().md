---
source_file: "src/api/engine.cpp"
type: "code"
community: "Expected Shell Data"
location: "L161"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# LoadJob::scene()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::LoadJob::scene` · in [[engine.cpp]] · [src/api/engine.cpp:161](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:161)

```cpp
std::shared_ptr<const Scene> LoadJob::scene() const {
  return static_cast<const Impl&>(*core_).scene;
}
```
<!-- context:end -->

## Connections
- [[LoadJob]] - `method` [EXTRACTED]
- [[Scene_10]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data