---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 170"
location: "L129"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_170
---

# fine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:129](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:129)

```cpp
  float allow;       // how much a decision beside a boundary may add to an error, in mm
  float slack;       // how far off the file's own gaps may make a distance, in mm
  const Fine* fine;  // for a second look in float64. Null: there is none
```
<!-- context:end -->

## Connections
- [[View]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_170