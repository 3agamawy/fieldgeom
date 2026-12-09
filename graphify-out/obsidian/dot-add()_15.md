---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 32"
location: "L348"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::add` · in [[service.cpp]] · [apps/service/service.cpp:348](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:348)

```cpp
  std::string add(std::shared_ptr<Work> work) {
    const std::lock_guard<std::mutex> lock(mutex);
    if (models.find(work->model->id) == models.end()) throw Refused(404, "the model was closed");
    if (works.size() >= kMostJobs) throw Refused(429, "too many jobs are open");
    work->id = next++;
    const std::uint64_t id = work->id;
    works.emplace(id, std::move(work));
    return id_json(id);
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-deviation()]] - `calls` [EXTRACTED]
- [[dot-find()_8]] - `calls` [EXTRACTED]
- [[dot-slice()]] - `calls` [EXTRACTED]
- [[dot-surface()_6]] - `calls` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[id_json()]] - `calls` [EXTRACTED]
- [[impl__1]] - `method` [EXTRACTED]
- [[shared_ptr_25]] - `references` [EXTRACTED]
- [[string_64]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32