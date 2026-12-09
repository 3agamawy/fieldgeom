---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 155"
location: "L103"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# steps

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.h]] · [include/fieldgeom/brep/patch.h:103](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:103)

```cpp
  std::function<bool(double, Vec3&)> at;  // the point at t, from 0 at the start to 1 at the end
  int steps = 16;                         // how many equal steps show its shape
```
<!-- context:end -->

## Connections
- [[BoundaryRun]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155