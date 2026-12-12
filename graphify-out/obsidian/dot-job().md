---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 167"
location: "L169"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_167
---

# .job()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:169](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:169)

```cpp
  api::Job& job() const {
    if (surface != nullptr) return *surface;
    if (scan != nullptr) return *scan;
    if (direct != nullptr) return *direct;
    if (witness != nullptr) return *witness;
    if (dfm != nullptr) return *dfm;
    return *eval;
  }
```
<!-- context:end -->

## Connections
- [[Job]] - `references` [EXTRACTED]
- [[Work]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_167