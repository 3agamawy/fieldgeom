---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 154"
location: "L225"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
---

# LoopPoints

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:225](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:225)

```cpp
// Every loop of a face as points, for the two slow tests below when they are asked many times.
using LoopPoints = std::vector<std::vector<Vec3>>;
```
<!-- context:end -->

## Connections
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[face_loops()]] - `references` [EXTRACTED]
- [[to_boundary()]] - `references` [EXTRACTED]
- [[winding()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_154