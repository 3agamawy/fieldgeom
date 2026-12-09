---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 249"
location: "L272"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# ImportJob::ImportJob()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob::ImportJob` · in [[engine.cpp]] · [src/api/engine.cpp:272](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:272)

```cpp
ImportJob::ImportJob(std::unique_ptr<Impl> impl) : Job(std::move(impl)) {}
```
<!-- context:end -->

## Connections
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249