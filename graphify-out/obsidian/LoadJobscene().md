---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 84"
location: "L263"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_84
---

# LoadJob::scene()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::LoadJob::scene` · in [[engine.cpp]] · [src/api/engine.cpp:263](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:263)

```cpp
std::shared_ptr<const Scene> LoadJob::scene() const {
  return static_cast<const Impl&>(*core_).scene;
}
```
<!-- context:end -->

## Connections
- [[LoadJob]] - `method` [EXTRACTED]
- [[Scene_26]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_35]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_84