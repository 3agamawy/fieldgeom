---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L618"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::add` · in [[service.cpp]] · [apps/service/service.cpp:618](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:618)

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
- [[dot-dfm()_1]] - `calls` [EXTRACTED]
- [[dot-direct()]] - `calls` [EXTRACTED]
- [[dot-find()_9]] - `calls` [EXTRACTED]
- [[dot-slice()]] - `calls` [EXTRACTED]
- [[dot-surface()_6]] - `calls` [EXTRACTED]
- [[dot-witnesses()_1]] - `calls` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[id_json()]] - `calls` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122