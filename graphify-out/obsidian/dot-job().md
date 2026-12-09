---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 83"
location: "L136"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_83
---

# .job()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:136](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:136)

```cpp
  api::Job& job() const {
    return surface != nullptr ? static_cast<api::Job&>(*surface) : static_cast<api::Job&>(*eval);
  }
```
<!-- context:end -->

## Connections
- [[Job]] - `references` [EXTRACTED]
- [[Work]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_83