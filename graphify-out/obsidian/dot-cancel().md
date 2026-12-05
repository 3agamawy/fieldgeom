---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Engine Import Jobs"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Engine_Import_Jobs
---

# .cancel()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob::cancel` · in [[engine.h]] · [include/fieldgeom/api/engine.h:47](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:47)

```cpp
  JobProgress progress() const;  // cheap, from any thread, at any time
  void cancel();                 // cooperative: the import stops at its next check
```
<!-- context:end -->

## Connections
- [[ImportJob]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Engine_Import_Jobs