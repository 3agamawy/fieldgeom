---
source_file: "src/api/engine.cpp"
type: "code"
community: "Engine Import Jobs"
location: "L98"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Engine_Import_Jobs
---

# ImportJob::cancel()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob::cancel` · in [[engine.cpp]] · [src/api/engine.cpp:98](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:98)

```cpp
void ImportJob::cancel() { impl_->cancel.store(true, std::memory_order_relaxed); }
```
<!-- context:end -->

## Connections
- [[ImportJob]] - `method` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Engine_Import_Jobs