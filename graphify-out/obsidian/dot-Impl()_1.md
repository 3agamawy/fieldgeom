---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 239"
location: "L300"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_239
---

# .Impl()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::Impl` · in [[service.cpp]] · [apps/service/service.cpp:300](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:300)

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
- [[impl__1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_239