---
source_file: "src/api/engine.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L154"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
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
- [[Scene_4]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[scene_6]] - `defines` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]
- [[source_8]] - `defines` [EXTRACTED]
- [[unique_ptr_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity