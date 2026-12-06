---
source_file: "src/api/engine.cpp"
type: "code"
community: "Engine Import Jobs"
location: "L106"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Engine_Import_Jobs
---

# ImportJob::failure()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob::failure` · in [[engine.cpp]] · [src/api/engine.cpp:106](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:106)

```cpp
const std::string& ImportJob::failure() const { return impl_->failure; }
```
<!-- context:end -->

## Connections
- [[ImportJob]] - `method` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[string_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Engine_Import_Jobs