---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 221"
location: "L271"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_221
---

# .gpu()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ScanJob::gpu` · in [[engine.h]] · [include/fieldgeom/api/engine.h:271](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:271)

```cpp
  std::shared_ptr<const view::WitnessCache> points() const;  // after wait(): the ones used
  const GpuUse& gpu() const;                                 // after wait()
```
<!-- context:end -->

## Connections
- [[ScanJob]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_221