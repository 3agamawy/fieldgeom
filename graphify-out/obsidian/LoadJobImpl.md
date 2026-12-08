---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 159"
location: "L189"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# LoadJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::LoadJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:189](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:189)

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
- [[Scene_6]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[scene_8]] - `defines` [EXTRACTED]
- [[shared_ptr_10]] - `references` [EXTRACTED]
- [[source_4]] - `defines` [EXTRACTED]
- [[unique_ptr_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159