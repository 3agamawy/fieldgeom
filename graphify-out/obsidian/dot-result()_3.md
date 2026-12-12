---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L1218"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# .result()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::result` · in [[service.cpp]] · [apps/service/service.cpp:1218](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:1218)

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
    Model& m = *work.model;
    // The points a comparison made for itself are as coarse as the scan: they are not kept
    // for plan B, which shows finer ones.
    if (work.scan != nullptr) return map_pack(work, work.scan->samples());
    if (work.direct != nullptr) {
      {
        const std::lock_guard<std::mutex> keep(m.mutex);
        m.occupancy = work.direct->occupancy();
        m.occupancy_of = work.scene;
      }
      return direct_pack(work);
    }
    if (work.witness != nullptr) {
      {
        const std::lock_guard<std::mutex> keep(m.mutex);
        m.witnesses = work.witness->cache();
        m.witnesses_of = work.scene;
      }
      return witness_pack(work);
    }
    if (work.dfm != nullptr) return dfm_pack(work);
    return slice_pack(work.eval->samples(), work.eval->gpu(), *work.model);
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[dfm_pack()]] - `calls` [EXTRACTED]
- [[direct_pack()]] - `calls` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[map_pack()]] - `calls` [EXTRACTED]
- [[slice_pack()]] - `calls` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]
- [[surface_pack()]] - `calls` [EXTRACTED]
- [[witness_pack()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171