---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 84"
location: "L256"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_84
---

# LoadJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::LoadJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:256](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:256)

```cpp
// --------------------------------------------------------------------------------- load
struct LoadJob::Impl final : Job::Core {
  std::unique_ptr<io::ByteSource> source;
  std::shared_ptr<const Scene> scene;
};
```
<!-- context:end -->

## Connections
- [[ByteSource]] - `references` [EXTRACTED]
- [[Core_2]] - `inherits` [EXTRACTED]
- [[Scene_26]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[scene_27]] - `defines` [EXTRACTED]
- [[shared_ptr_35]] - `references` [EXTRACTED]
- [[source_11]] - `defines` [EXTRACTED]
- [[unique_ptr_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_84