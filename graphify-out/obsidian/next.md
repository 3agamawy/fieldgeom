---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L1388"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# next

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:1388](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:1388)

```cpp
  std::unique_ptr<api::Engine> engine;  // outlives its jobs
  std::mutex mutex;                     // for the two lists
  std::uint64_t next = 1;
```
<!-- context:end -->

## Connections
- [[impl_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122