---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 239"
location: "L680"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_239
---

# .stop()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::stop` · in [[service.cpp]] · [apps/service/service.cpp:680](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:680)

```cpp
  void stop() {
    server.stop();
    if (thread.joinable()) thread.join();
    for (const auto& [id, work] : works) work->job().cancel();
    for (const auto& [id, m] : models) m->load->cancel();
    works.clear();
    models.clear();
  }
```
<!-- context:end -->

## Connections
- [[dot-stop()]] - `calls` [EXTRACTED]
- [[ServiceService()]] - `calls` [EXTRACTED]
- [[impl__1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_239