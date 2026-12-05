---
source_file: "src/api/engine.cpp"
type: "code"
community: "Engine Import Jobs"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Engine_Import_Jobs
---

# ImportJob::ImportJob()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:86](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:86)

```cpp
ImportJob::ImportJob(std::unique_ptr<Impl> impl) : impl_(std::move(impl)) {}
```
<!-- context:end -->

## Connections
- [[dot-wait()]] - `calls` [INFERRED]
- [[cancel]] - `calls` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Engine_Import_Jobs