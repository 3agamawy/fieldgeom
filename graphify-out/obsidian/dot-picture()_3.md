---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L1252"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .picture()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::picture` · in [[service.cpp]] · [apps/service/service.cpp:1252](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:1252)

```cpp
  // The latest picture of a drawing that goes on.
  static std::string picture(Work& work) {
    if (work.surface == nullptr) throw Refused(409, "only a drawing has pictures");
    const std::shared_ptr<const mesh::Surface> shown = work.surface->picture();
    if (shown == nullptr)
      throw Refused(409, "there is no picture: none yet, or the drawing is over");
    return surface_pack(*shown, api::GpuUse{}, *work.model);
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]
- [[surface_pack()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122