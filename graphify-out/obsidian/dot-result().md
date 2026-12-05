---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Engine Import Jobs"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Engine_Import_Jobs
---

# .result()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob::result` · in [[engine.h]] · [include/fieldgeom/api/engine.h:52](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:52)

```cpp
  // After wait(): what was read. Empty unless the job succeeded: a job that failed or was
  // cancelled publishes nothing.
  const io::ImportResult& result() const;
```
<!-- context:end -->

## Connections
- [[ImportJob]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Engine_Import_Jobs