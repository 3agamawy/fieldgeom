---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 88"
location: "L280"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# LoadJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::LoadJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:280](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:280)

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
- [[Core_1]] - `inherits` [EXTRACTED]
- [[Scene_40]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[scene_42]] - `defines` [EXTRACTED]
- [[shared_ptr_57]] - `references` [EXTRACTED]
- [[source_12]] - `defines` [EXTRACTED]
- [[unique_ptr_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88