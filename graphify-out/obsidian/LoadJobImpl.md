---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 109"
location: "L247"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# LoadJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::LoadJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:247](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:247)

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
- [[Scene_3]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[scene_5]] - `defines` [EXTRACTED]
- [[shared_ptr]] - `references` [EXTRACTED]
- [[source_1]] - `defines` [EXTRACTED]
- [[unique_ptr]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109