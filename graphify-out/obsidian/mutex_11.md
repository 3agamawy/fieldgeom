---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L1387"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# mutex

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:1387](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:1387)

```cpp
  std::unique_ptr<api::Engine> engine;  // outlives its jobs
  std::mutex mutex;                     // for the two lists
```
<!-- context:end -->

## Connections
- [[impl_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122