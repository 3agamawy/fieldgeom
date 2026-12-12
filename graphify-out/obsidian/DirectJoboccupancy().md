---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 88"
location: "L517"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# DirectJob::occupancy()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DirectJob::occupancy` · in [[engine.cpp]] · [src/api/engine.cpp:517](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:517)

```cpp
std::shared_ptr<const view::Occupancy> DirectJob::occupancy() const {
  return static_cast<const Impl&>(*core_).occupancy;
}
```
<!-- context:end -->

## Connections
- [[DirectJob]] - `method` [EXTRACTED]
- [[Occupancy]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_57]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88