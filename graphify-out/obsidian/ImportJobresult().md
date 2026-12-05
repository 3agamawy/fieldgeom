---
source_file: "src/api/engine.cpp"
type: "code"
community: "Engine Import Jobs"
location: "L105"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Engine_Import_Jobs
---

# ImportJob::result()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob::result` · in [[engine.cpp]] · [src/api/engine.cpp:105](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:105)

```cpp
const io::ImportResult& ImportJob::result() const { return impl_->result; }
```
<!-- context:end -->

## Connections
- [[ImportJob]] - `method` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Engine_Import_Jobs