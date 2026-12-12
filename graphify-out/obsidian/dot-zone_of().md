---
source_file: "include/fieldgeom/process/stock.h"
type: "code"
community: "Community 146"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_146
---

# .zone_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock::zone_of` · in [[stock.h]] · [include/fieldgeom/process/stock.h:95](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/stock.h:95)

```cpp
  // The zone of the tool that cut the surface of this record (SurfaceRole::CuttingFlute, Shank
  // and so on). None for a record that is no cut surface.
  SurfaceRole zone_of(PatchId record, std::uint64_t state) const;
```
<!-- context:end -->

## Connections
- [[Stock]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_146