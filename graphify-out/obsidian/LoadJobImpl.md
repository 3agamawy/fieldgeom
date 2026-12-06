---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 80"
location: "L154"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_80
---

# LoadJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::LoadJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:154](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:154)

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
- [[Core]] - `inherits` [EXTRACTED]
- [[Scene_11]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[scene_13]] - `defines` [EXTRACTED]
- [[shared_ptr_13]] - `references` [EXTRACTED]
- [[source_12]] - `defines` [EXTRACTED]
- [[unique_ptr_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_80