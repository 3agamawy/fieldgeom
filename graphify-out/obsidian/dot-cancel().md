---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 187"
location: "L119"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_187
---

# .cancel()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Job::cancel` · in [[engine.h]] · [include/fieldgeom/api/engine.h:119](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:119)

```cpp
  JobProgress progress() const;  // cheap, from any thread, at any time
  void cancel();                 // cooperative: the work stops at its next check
```
<!-- context:end -->

## Connections
- [[Job]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_187