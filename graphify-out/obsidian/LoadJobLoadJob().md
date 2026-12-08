---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 83"
location: "L194"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_83
---

# LoadJob::LoadJob()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::LoadJob::LoadJob` · in [[engine.cpp]] · [src/api/engine.cpp:194](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:194)

```cpp
LoadJob::LoadJob(std::unique_ptr<Impl> impl) : Job(std::move(impl)) {}
```
<!-- context:end -->

## Connections
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_83