---
source_file: "src/api/engine.cpp"
type: "code"
community: "Expected Shell Data"
location: "L159"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# LoadJob::LoadJob()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::LoadJob::LoadJob` · in [[engine.cpp]] · [src/api/engine.cpp:159](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:159)

```cpp
LoadJob::LoadJob(std::unique_ptr<Impl> impl) : Job(std::move(impl)) {}
```
<!-- context:end -->

## Connections
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data