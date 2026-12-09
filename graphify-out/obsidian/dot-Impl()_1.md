---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 230"
location: "L355"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_230
---

# .Impl()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::Impl` · in [[service.cpp]] · [apps/service/service.cpp:355](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:355)

```cpp
  explicit Impl(const Config& c) : config(c), key(new_key()) {
    api::EngineConfig e;
    e.threads = std::max(1U, c.threads);
    e.gpu = c.gpu;
    engine = api::Engine::create(e);
    routes();
  }
```
<!-- context:end -->

## Connections
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[Config]] - `references` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_230