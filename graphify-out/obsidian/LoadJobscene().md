---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 83"
location: "L249"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_83
---

# LoadJob::scene()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::LoadJob::scene` · in [[engine.cpp]] · [src/api/engine.cpp:249](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:249)

```cpp
std::shared_ptr<const Scene> LoadJob::scene() const {
  return static_cast<const Impl&>(*core_).scene;
}
```
<!-- context:end -->

## Connections
- [[LoadJob]] - `method` [EXTRACTED]
- [[Scene_2]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_83