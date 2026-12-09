---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 184"
location: "L776"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# .stop()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::stop` · in [[service.cpp]] · [apps/service/service.cpp:776](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:776)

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
- [[impl_]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184