---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 212"
location: "L351"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_212
---

# .scan()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::scan` · in [[engine.h]] · [include/fieldgeom/api/engine.h:351](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:351)

```cpp
  // The checks of fieldgeom/api/checks.h as jobs. Each starts and returns at once.
  std::unique_ptr<ScanJob> scan(std::shared_ptr<const Scene> scene, ScanRequest request);
```
<!-- context:end -->

## Connections
- [[Engine_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_212