---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 196"
location: "L404"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_196
---

# SurfaceJob::picture()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::picture` · in [[engine.cpp]] · [src/api/engine.cpp:404](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:404)

```cpp
std::shared_ptr<const mesh::Surface> SurfaceJob::picture(std::uint64_t* number) const {
  const Impl& impl = static_cast<const Impl&>(*core_);
  const std::lock_guard<std::mutex> lock(impl.picture_mutex);
  if (number != nullptr) *number = impl.pictures;
  return impl.picture;
}
```
<!-- context:end -->

## Connections
- [[Surface_10]] - `references` [EXTRACTED]
- [[SurfaceJob]] - `method` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_14]] - `references` [EXTRACTED]
- [[uint64_t_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_196