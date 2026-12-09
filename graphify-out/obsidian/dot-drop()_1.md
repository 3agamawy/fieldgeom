---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 240"
location: "L605"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# .drop()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::drop` · in [[service.cpp]] · [apps/service/service.cpp:605](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:605)

```cpp
  std::string drop(const std::shared_ptr<Work>& work) {
    work->job().cancel();
    const std::lock_guard<std::mutex> lock(mutex);
    works.erase(work->id);
    return "{}";
  }
```
<!-- context:end -->

## Connections
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[impl__1]] - `method` [EXTRACTED]
- [[shared_ptr_25]] - `references` [EXTRACTED]
- [[string_64]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240