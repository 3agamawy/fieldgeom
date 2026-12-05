---
source_file: "src/api/engine.cpp"
type: "code"
community: "Engine Import Jobs"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Engine_Import_Jobs
---

# cancel

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:79](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:79)

```cpp
  std::atomic<bool> cancel{false};
```
<!-- context:end -->

## Connections
- [[ImportJobImpl]] - `defines` [EXTRACTED]
- [[ImportJobImportJob()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Engine_Import_Jobs