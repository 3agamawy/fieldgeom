---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 295"
location: "L268"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_295
---

# .report()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ScanJob::report` · in [[engine.h]] · [include/fieldgeom/api/engine.h:268](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:268)

```cpp
  std::span<const eval::Sample> samples() const;  // after wait(): one per point of the mesh
  const ScanReport& report() const;               // after wait()
```
<!-- context:end -->

## Connections
- [[ScanJob]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_295