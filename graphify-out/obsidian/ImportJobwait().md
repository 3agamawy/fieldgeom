---
source_file: "src/api/engine.cpp"
type: "code"
community: "Engine Import Jobs"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Engine_Import_Jobs
---

# ImportJob::wait()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob::wait` · in [[engine.cpp]] · [src/api/engine.cpp:100](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:100)

```cpp
JobState ImportJob::wait() {
  if (impl_->thread.joinable()) impl_->thread.join();
  return progress().state;
}
```
<!-- context:end -->

## Connections
- [[ImportJob]] - `method` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[progress]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Engine_Import_Jobs