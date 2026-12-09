---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 236"
location: "L800"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_236
---

# Service::Service()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:800](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:800)

```cpp
Service::Service(const Config& config) : impl_(std::make_unique<Impl>(config)) {}
```
<!-- context:end -->

## Connections
- [[dot-stop()_1]] - `calls` [EXTRACTED]
- [[Config]] - `references` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_236