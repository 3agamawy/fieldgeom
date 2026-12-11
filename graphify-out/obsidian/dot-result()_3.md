---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L686"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# .result()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::result` · in [[service.cpp]] · [apps/service/service.cpp:686](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:686)

```cpp
  static std::string result(Work& work) {
    const api::JobProgress p = work.job().progress();
    if (p.state == api::JobState::Failed) throw Refused(409, work.job().failure());
    if (p.state != api::JobState::Succeeded) throw Refused(409, "the job is not finished");
    const std::lock_guard<std::mutex> lock(work.mutex);
    work.job().wait();
    if (work.surface != nullptr) {
      return surface_pack(work.surface->surface(), work.surface->gpu(), *work.model);
    }
    if (!work.mesh.points.empty()) return map_pack(work, work.eval->samples());
    return slice_pack(work.eval->samples(), work.eval->gpu(), *work.model);
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[map_pack()]] - `calls` [EXTRACTED]
- [[slice_pack()]] - `calls` [EXTRACTED]
- [[string_11]] - `references` [EXTRACTED]
- [[surface_pack()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171