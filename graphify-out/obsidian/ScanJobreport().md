---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 295"
location: "L647"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_295
---

# ScanJob::report()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ScanJob::report` · in [[engine.cpp]] · [src/api/engine.cpp:647](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:647)

```cpp
const ScanReport& ScanJob::report() const { return static_cast<const Impl&>(*core_).result; }
```
<!-- context:end -->

## Connections
- [[ScanJob]] - `method` [EXTRACTED]
- [[ScanReport]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_295