---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 88"
location: "L643"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# ScanJob::ScanJob()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ScanJob::ScanJob` · in [[engine.cpp]] · [src/api/engine.cpp:643](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:643)

```cpp
ScanJob::ScanJob(std::unique_ptr<Impl> impl) : Job(std::move(impl)) {}
```
<!-- context:end -->

## Connections
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88