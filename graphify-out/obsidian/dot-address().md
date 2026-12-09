---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 150"
location: "L797"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_150
---

# .address()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::address` · in [[service.cpp]] · [apps/service/service.cpp:797](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:797)

```cpp
  // Where it listens: 127.0.0.1, this computer only, unless it was given an address (--listen).
  std::string address() const { return config.listen.empty() ? "127.0.0.1" : config.listen; }
```
<!-- context:end -->

## Connections
- [[dot-url()]] - `calls` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[string_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_150