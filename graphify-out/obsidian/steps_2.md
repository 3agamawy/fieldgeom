---
source_file: "include/fieldgeom/query/query.h"
type: "code"
community: "Community 180"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_180
---

# steps

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[query.h]] · [include/fieldgeom/query/query.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/query/query.h:50)

```cpp
  double within = 0.0;  // the surface is no farther from `point` than this, mm
  eval::Sample sample;  // the field there
  std::uint32_t steps = 0;
```
<!-- context:end -->

## Connections
- [[RayHit]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_180